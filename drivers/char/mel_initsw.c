/********************************************************************************
 *                                                                              *
 *      MELCO initsw driver                                                     *
 *                                                                              *
 *      Author : shatakeyama @ NTT-DATA-ITEC                                    *
 *      Author : mfujisawa @ NTT-DATA-ITEC                                      *
 *                                                                              *
 *******************************************************************************/
#include <linux/init.h>
#include <linux/module.h>
#include <linux/config.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/timer.h>
#include <linux/version.h>
#include <linux/poll.h>
#include <linux/proc_fs.h>
#include <linux/delay.h>

#include "ralink_gpio.h"

#ifdef __LOCAL_DEBUG__
#define DBG(args...) printk(args)
#else
#define DBG(args...)
#endif

#define ADJUST_JIFFIES(a)  (HZ * a / 100)    // Linux 2.6: 1 jiffies = 1ms  / Linux 2.4: 1 jiffies = 10ms 

#define LED_ON	0
#define LED_OFF 1

#define INTERNET_G_LED	41		//Internet ON LED(Green)
#define ROUTER_G_LED	42		//Router ON LED(Green)
#define ROUTER_O_LED	43		//Router Off LED(Orange)
#define INTERNET_O_LED	44		//Internet Off LED(Orange)
#define WLAN_O_LED		45		//Wireless Off LED(Orange)
#define DIAG_G_LED		46		//Diag ON LED(Green)
#define DIAG_O_LED		47		//Diag Off LED(Orange)
#define WLAN_G_LED		48		//Wireless ON LED(Green)

#define CMD_OFF		'0'			//OFF
#define CMD_O_ON	'1'			//Oragne 
#define CMD_G_ON	'2'			//Green
#define CMD_G_B1	'3'			//Green Blink1
#define CMD_G_B2	'4'			//Green Blink2
#define CMD_G_B3	'5'			//Green Blink3 (30min)
#define CMD_O_B1	'6'			//Orange Blink 
#define CMD_GO_B1	'7'			//Green Orange Each Blink

static void ra_set_pin_dir_out(u32 pin)
{
	u32 reg_value;
	u32 tmp;

	if(pin <32 || pin > 63)
		return;

	reg_value = le32_to_cpu(*(volatile u32 *)(RALINK_REG_PIO6332DIR));
	
	tmp = 1<<(pin - 32);
	reg_value |= tmp;

	*(volatile u32 *)(RALINK_REG_PIO6332DIR) = cpu_to_le32(reg_value);

	return;
}

static void ra_set_pin_value(u32 pin, u32 value)
{
	u32 reg_value;
	u32 tmp;

	if(pin <32 || pin>63)
		return;

	reg_value = le32_to_cpu(*(volatile u32 *)(RALINK_REG_PIO6332DATA));

	tmp = 1<<(pin - 32);
	if(value == 1)
		reg_value |= tmp;
	else
		reg_value &= (~tmp);

	*(volatile u32 *)(RALINK_REG_PIO6332DATA) = cpu_to_le32(reg_value);

	return;
}


static void init_led_status(void)
{
	u32 gpiomode;

	//make sure gpio pin 41~48 work in gpio mode
	gpiomode = le32_to_cpu(*(volatile u32 *)(RALINK_REG_GPIOMODE));
	gpiomode |= RALINK_GPIOMODE_SDXC;
	*(volatile u32 *)(RALINK_REG_GPIOMODE) = cpu_to_le32(gpiomode);

	//set led direction
	ra_set_pin_dir_out(INTERNET_G_LED);
	ra_set_pin_dir_out(INTERNET_O_LED);
	ra_set_pin_dir_out(ROUTER_G_LED);
	ra_set_pin_dir_out(ROUTER_O_LED);
	ra_set_pin_dir_out(WLAN_G_LED);
	ra_set_pin_dir_out(WLAN_O_LED);
	ra_set_pin_dir_out(DIAG_G_LED);
	ra_set_pin_dir_out(DIAG_O_LED);

	//set led init status diag green, other off
	ra_set_pin_value(DIAG_G_LED, LED_ON);
	ra_set_pin_value(DIAG_O_LED, LED_OFF);
	ra_set_pin_value(INTERNET_G_LED, LED_OFF);
	ra_set_pin_value(INTERNET_O_LED, LED_OFF);
	ra_set_pin_value(ROUTER_G_LED, LED_OFF);
	ra_set_pin_value(ROUTER_O_LED, LED_OFF);
	ra_set_pin_value(WLAN_G_LED, LED_OFF);
	ra_set_pin_value(WLAN_O_LED, LED_OFF);

	return;
}

//==============================================================

void add_mel_timer(struct timer_list * timer) {
	if(timer_pending(timer)) {
		del_timer_sync(timer);
	}
	add_timer(timer);
	return;
}

struct proc_dir_entry *create_proc_read_write_entry(const char *name,
        mode_t mode, struct proc_dir_entry *base, 
        read_proc_t *read_proc, write_proc_t *write_proc, void * data)
{
	struct proc_dir_entry *res=create_proc_entry(name,mode,base);
	if (res) {
		res->read_proc=read_proc;
		res->write_proc=write_proc;
		res->data=data;
	}
	return res;
}

#define SIZEOF_TIMER(VAR)	(sizeof(VAR)/sizeof(struct timer_list))

void init_brink_timer(struct timer_list *p_timer_list, int timer_num)
{
	int i=0;
	for (i=0;i<timer_num;i++) {
		init_timer(p_timer_list + i);
	}
}

void clear_brink_timer(struct timer_list *p_timer_list, int timer_num)
{
	int i=0;
	for (i=0;i<timer_num;i++) {
		del_timer(p_timer_list + i);          
		init_timer(p_timer_list + i);
	}
}

void clear_brink_timer_sync(struct timer_list *p_timer_list, int timer_num)
{
	int i=0;
	for (i=0;i<timer_num;i++) {
		del_timer_sync(p_timer_list + i);          
	}
}

int set_led_brink(char cmd, struct timer_list *p_timer_list, int timer_num,
	void (*brinkset_handler)(unsigned long),
	void (*led_handler)(unsigned long), unsigned long set_on, unsigned long set_off
)
{

#define M_SET_TIMER(IDX,FUNC,EXPIRE,DATA) { \
	p_timer_list[IDX].function = FUNC; \
	p_timer_list[IDX].expires = (jiffies + ADJUST_JIFFIES(EXPIRE)); \
	p_timer_list[IDX].data = DATA; \
	add_mel_timer(&p_timer_list[IDX]); \
}

 	/* Blink 3*/
 	if( (cmd == 3)&&(timer_num>=2)) {
		led_handler(set_on);
		M_SET_TIMER(0, led_handler,      10,  set_off);
		M_SET_TIMER(1, brinkset_handler, 20,  cmd);
	}
 	/* Blink 2*/
	else if( (cmd == 2)&&(timer_num>=4)) {
		led_handler(set_on);
		M_SET_TIMER(0, led_handler,      20,  set_off);
		M_SET_TIMER(1, led_handler,      30,  set_on);
		M_SET_TIMER(2, led_handler,      50,  set_off);
		M_SET_TIMER(3, brinkset_handler, 100, cmd);
	}
 	/* Blink1 */
	else if( (cmd == 1)&&(timer_num>=2)) {
		led_handler(set_on);
		M_SET_TIMER(0, led_handler,      100,  set_off);
		M_SET_TIMER(1, brinkset_handler, 200, cmd);
	}
	
	return 0;
}


// ----------------------------Wireless LED --------------------
char wireless_led_cmd[4];
char wireless_led_status[4];

unsigned long wireless_led_set_on=0;
unsigned long wireless_led_set_off = 0;
struct timer_list wireless_led_timer[5];
struct timer_list wireless_ext_timer[1];

static void wireless_led_on_green(unsigned long data) {
	ra_set_pin_value(WLAN_G_LED, LED_ON);
}
static void wireless_led_on_orange(unsigned long data) {
	ra_set_pin_value(WLAN_O_LED, LED_ON);
}
static void wireless_led_off_green(unsigned long data) {
	ra_set_pin_value(WLAN_G_LED, LED_OFF);
}
static void wireless_led_off_orange(unsigned long data) {
	ra_set_pin_value(WLAN_O_LED, LED_OFF);
}
static void wireless_led_off(unsigned long data) {
	ra_set_pin_value(WLAN_G_LED, LED_OFF);
	ra_set_pin_value(WLAN_O_LED, LED_OFF);
}

static void wireless_led_set(unsigned long data) {

	//bit0: control Orange.
	if( (data&(1<<0)) ){
		wireless_led_on_orange(0);
	}else{
		wireless_led_off_orange(0);
	}

	//bit1: control Green
	if( (data&(1<<1)) ){
		wireless_led_on_green(0);
	}else{
		wireless_led_off_green(0);
	}
}

void set_wireless_led_status(char* mode);

void set_wireless_led_brink(unsigned long cmd) {
	set_led_brink(cmd, wireless_led_timer, SIZEOF_TIMER(wireless_led_timer),
		set_wireless_led_brink, wireless_led_set, wireless_led_set_on, wireless_led_set_off);
}

void set_wireless_blink3_end(unsigned long cmd) {
	wireless_led_status[0] = CMD_G_ON;
	set_wireless_led_status(wireless_led_status);
}

void set_wireless_blink3_timer(unsigned long cmd) {
	wireless_ext_timer[0].expires = jiffies + (30*60*HZ);
	wireless_ext_timer[0].function = set_wireless_blink3_end;
	wireless_ext_timer[0].data = cmd;
	add_timer(&wireless_ext_timer[0]);
}

void set_wireless_led_status(char* mode) {
	int brink_cmd = 0;

	if(mode[0] >= CMD_OFF && mode[0] <= CMD_GO_B1){

		clear_brink_timer(wireless_ext_timer, SIZEOF_TIMER(wireless_ext_timer));
		clear_brink_timer(wireless_led_timer, SIZEOF_TIMER(wireless_led_timer));

		if(mode[0] == CMD_OFF){
			wireless_led_off(0);
		}else if(mode[0] == CMD_O_ON){
			wireless_led_on_orange(0);
			wireless_led_off_green(0);
		}else if(mode[0] == CMD_G_ON){
			wireless_led_on_green(0);
			wireless_led_off_orange(0);
		}else if(mode[0] == CMD_O_B1){
			brink_cmd = 1;
			wireless_led_set_on = 1;	//bit0: control Orange. bit1: control Green
			wireless_led_set_off = 0;
			set_wireless_led_brink(brink_cmd);
		}else if(mode[0] == CMD_G_B2){
			brink_cmd = 2;
			wireless_led_set_on = 2; 	//bit0: control Orange. bit1: control Green
			wireless_led_set_off = 0;
			set_wireless_led_brink(brink_cmd);
		}else if(mode[0] == CMD_G_B3){
			brink_cmd = 3;
			wireless_led_set_on = 2;	//bit0: control Orange. bit1: control Green
			wireless_led_set_off = 0;
			set_wireless_led_brink(brink_cmd);
			set_wireless_blink3_timer(brink_cmd);
		}
	}
	
}

int wireless_led_write_proc(struct file *file, const char  *buffer, unsigned long count, void *data)
{
	int len = 0;
	len = (count >= sizeof(wireless_led_status)) ? sizeof(wireless_led_status) : count;

	if(copy_from_user(wireless_led_status, buffer, len)){
		return -EFAULT;
	}
	wireless_led_status[sizeof(wireless_led_status)-1]=0;

	set_wireless_led_status(wireless_led_status);

	return len;
}  
int wireless_led_read_proc(char *buf, char **start, off_t off, int count, int *eof, void *data)
{
        int len = 0;
        len = sprintf(buf,"%s\n", wireless_led_status);
        return len;
}

//-------------------------diag LED ----------------
char diag_led_cmd[4];
char diag_led_status[32];
unsigned long diag_blink_time =0;

unsigned long diag_led_set_on=0;
unsigned long diag_led_set_off = 0;
struct timer_list diag_led_timer[5];
struct timer_list diag_ext_timer[1];

static void diag_led_on_green(unsigned long data) {
	ra_set_pin_value(DIAG_G_LED, LED_ON);
}
static void diag_led_on_orange(unsigned long data) {
	ra_set_pin_value(DIAG_O_LED, LED_ON);
}
static void diag_led_off_green(unsigned long data) {
	ra_set_pin_value(DIAG_G_LED, LED_OFF);
}
static void diag_led_off_orange(unsigned long data) {
	ra_set_pin_value(DIAG_O_LED, LED_OFF);
}
static void diag_led_off(unsigned long data) {
	ra_set_pin_value(DIAG_G_LED, LED_OFF);
	ra_set_pin_value(DIAG_O_LED, LED_OFF);
}

static void diag_led_set(unsigned long data) {

	//bit0: control Orange.
	if( (data&(1<<0)) ){
		diag_led_on_orange(0);
	}else{
		diag_led_off_orange(0);
	}

	//bit1: control Green
	if( (data&(1<<1)) ){
		diag_led_on_green(0);
	}else{
		diag_led_off_green(0);
	}
}

void set_diag_led_status(char* mode);

void set_diag_led_brink(unsigned long cmd) {
	set_led_brink(cmd, diag_led_timer, SIZEOF_TIMER(diag_led_timer),
		set_diag_led_brink, diag_led_set, diag_led_set_on, diag_led_set_off);
}

void set_diag_blink1_end(unsigned long cmd) {
	diag_led_status[0] = CMD_G_ON;
	set_diag_led_status(diag_led_status);
}

void set_diag_blink1_timer(unsigned long cmd) {
	diag_ext_timer[0].expires = jiffies + (diag_blink_time*HZ);
	diag_ext_timer[0].function = set_diag_blink1_end;
	diag_ext_timer[0].data = cmd;
	add_timer(&diag_ext_timer[0]);
}

void set_diag_led_status(char* mode) {
	int brink_cmd = 0;

	if(mode[0] >= CMD_OFF && mode[0] <= CMD_GO_B1){

		clear_brink_timer(diag_led_timer, SIZEOF_TIMER(diag_led_timer));
		clear_brink_timer(diag_ext_timer, SIZEOF_TIMER(diag_ext_timer));

		if(mode[0] == CMD_OFF){
			diag_led_off(0);
		}else if(mode[0] == CMD_O_ON){
			diag_led_on_orange(0);
			diag_led_off_green(0);
		}else if(mode[0] == CMD_G_ON){
			diag_led_on_green(0);
			diag_led_off_orange(0);
		}else if(mode[0] == CMD_O_B1){
			brink_cmd = 1;
			diag_led_set_on = 1;	//bit0: control Orange. bit1: control Green
			diag_led_set_off = 0;
			set_diag_led_brink(brink_cmd);
		}else if(mode[0] == CMD_G_B1){
			brink_cmd = 1;
			diag_led_set_on = 2;	//bit0: control Orange. bit1: control Green
			diag_led_set_off = 0;
			set_diag_led_brink(brink_cmd);
			if(diag_blink_time > 0)
				set_diag_blink1_timer(brink_cmd);
		}
		else if(mode[0] == CMD_GO_B1){
			brink_cmd = 1;
			diag_led_set_on = 2;	//bit0: control Orange. bit1: control Green
			diag_led_set_off = 1;	//bit0: control Orange. bit1: control Green
			set_diag_led_brink(brink_cmd);
		}
	}
	
}

int diag_led_write_proc(struct file *file, const char  *buffer, unsigned long count, void *data)
{
	int len = 0;
	char* p;
	len = (count >= sizeof(diag_led_status)) ? sizeof(diag_led_status) : count;

	if(copy_from_user(diag_led_status, buffer, len)){
		return -EFAULT;
	}
	diag_led_status[sizeof(diag_led_status)-1]=0;

	//add duration for blink1
	diag_blink_time = 0;
	p = strchr(diag_led_status, ',');
	if(p != NULL && ++p != NULL){
		diag_blink_time = simple_strtoul(p, NULL, 10);
	}

	//printk("diag led status [%s], time= %lu\n", diag_led_status, diag_blink_time);
	set_diag_led_status(diag_led_status);

	return len;
}  
int diag_led_read_proc(char *buf, char **start, off_t off, int count, int *eof, void *data)
{
	int len = 0;
	len = sprintf(buf,"%s\n", diag_led_status);
	return len;
}

//------------------------router mode

char mode_led_cmd[4];
char mode_led_status[4];

static void router_led_off(void) {
	ra_set_pin_value(ROUTER_G_LED, LED_OFF);
	ra_set_pin_value(ROUTER_O_LED, LED_OFF);	
}

static void router_led_on_green(void) {
	ra_set_pin_value(ROUTER_O_LED, LED_OFF);	
	ra_set_pin_value(ROUTER_G_LED, LED_ON);
}
static void router_led_on_orange(void) {
	ra_set_pin_value(ROUTER_O_LED, LED_ON);	
	ra_set_pin_value(ROUTER_G_LED, LED_OFF);
}

void set_mode_led_status(char* mode) {
	
	if(mode[0] == CMD_OFF){
		router_led_off();
	}else if(mode[0] == CMD_O_ON){
		router_led_on_orange();
	}else if(mode[0] == CMD_G_ON){
		router_led_on_green();
	}

	return;
}

int mode_led_write_proc(struct file *file, const char  *buffer, unsigned long count, void *data)
{
	int len = 0;
	len = (count >= sizeof(mode_led_status)) ? sizeof(mode_led_status) : count;

	if(copy_from_user(mode_led_status, buffer, len)){
		return -EFAULT;
	}
	mode_led_status[sizeof(mode_led_status)-1]=0;

	set_mode_led_status(mode_led_status);

	return len;
}  
int mode_led_read_proc(char *buf, char **start, off_t off, int count, int *eof, void *data)
{
        int len = 0;
        len = sprintf(buf,"%s\n", mode_led_status);
        return len;
}


//----------------------------------- Internet LED -------------------------------------
char internet_led_cmd[4];
char internet_led_status[4];

static void internet_led_off(void) {
	ra_set_pin_value(INTERNET_G_LED, LED_OFF);
	ra_set_pin_value(INTERNET_O_LED, LED_OFF);	
}

static void internet_led_on_green(void) {
	ra_set_pin_value(INTERNET_O_LED, LED_OFF);	
	ra_set_pin_value(INTERNET_G_LED, LED_ON);
}
static void internet_led_on_orange(void) {
	ra_set_pin_value(INTERNET_O_LED, LED_ON);	
	ra_set_pin_value(INTERNET_G_LED, LED_OFF);
}

void set_internet_led_status(char* mode) {

	if(mode[0] == CMD_OFF){
		internet_led_off();
	}else if(mode[0] == CMD_O_ON){
		internet_led_on_orange();
	}else if(mode[0] == CMD_G_ON){
		internet_led_on_green();
	}

	return;
}

int internet_led_write_proc(struct file *file, const char  *buffer, unsigned long count, void *data)
{
	int len = 0;
	len = (count >= sizeof(internet_led_status)) ? sizeof(internet_led_status) : count;

	if(copy_from_user(internet_led_status, buffer, len)){
		return -EFAULT;
	}
	internet_led_status[sizeof(internet_led_status)-1]=0;

	set_internet_led_status(internet_led_status);

	return len;
}  
int internet_led_read_proc(char *buf, char **start, off_t off, int count, int *eof, void *data)
{
        int len = 0;
        len = sprintf(buf,"%s\n", internet_led_status);
        return len;
}

void static init_power_gpio()
{
	u32 value;

	/* set GPIO pin 0 as output */
	value = le32_to_cpu(*(volatile u32 *)(RALINK_REG_PIODIR));
	value |= 0x1;
	*(volatile u32 *)(RALINK_REG_PIODIR) = cpu_to_le32(value);

	/*Pull High GPIO pin 0, thus power button will not cut off the power supply */
	value = le32_to_cpu(*(volatile u32 *)(RALINK_REG_PIODATA));
	value |= 0x1;
	*(volatile u32 *)(RALINK_REG_PIODATA) = cpu_to_le32(value);
}


static int __init buffalo_led_init(void)
{
	init_led_status();

	init_power_gpio();

	init_brink_timer(diag_led_timer, SIZEOF_TIMER(diag_led_timer));
	init_brink_timer(diag_ext_timer, SIZEOF_TIMER(diag_ext_timer));
	create_proc_read_write_entry("driver/diagled_blink",0,NULL,diag_led_read_proc,diag_led_write_proc,diag_led_cmd);

	init_brink_timer(wireless_led_timer, SIZEOF_TIMER(wireless_led_timer));
	init_brink_timer(wireless_ext_timer, SIZEOF_TIMER(wireless_ext_timer));
	create_proc_read_write_entry("driver/wireless_blink",0,NULL,wireless_led_read_proc,wireless_led_write_proc,wireless_led_cmd);

	create_proc_read_write_entry("driver/inet_blink",0,NULL,internet_led_read_proc,internet_led_write_proc,internet_led_cmd);

	create_proc_read_write_entry("driver/mode_blink",0,NULL,mode_led_read_proc,mode_led_write_proc,mode_led_cmd);

	printk("@@@@@@#### buffalo_led_init initialized. \n");
    
	return 0;
}

static void __exit buffalo_led_exit(void)
{
	printk("mel_initsw_exit() \n");
	
	remove_proc_entry("driver/diagled_blink", NULL);
	clear_brink_timer_sync(diag_led_timer, SIZEOF_TIMER(diag_led_timer));

	remove_proc_entry("driver/wireless_blink", NULL);
	clear_brink_timer_sync(wireless_led_timer, SIZEOF_TIMER(wireless_led_timer));

	remove_proc_entry("driver/inet_blink", NULL);

	remove_proc_entry("driver/mode_blink", NULL);

}

module_init(buffalo_led_init);
module_exit(buffalo_led_exit);




