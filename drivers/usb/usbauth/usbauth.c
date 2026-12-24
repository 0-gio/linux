#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/completion.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/usb.h>

#define DESCRIPTION	"AVM USB WLAN Provisioning Driver"
#define VERSION		"1.0"
#define MODULE_NAME	"usbauth"
#define USB_VENDOR_ID 	0x057c
#define USB_DEVICE_ID 	0x5601

#ifndef CLONE_KERNEL
# define CLONE_KERNEL (CLONE_FS | CLONE_FILES | CLONE_SIGHAND)
#endif
//#define __STATUS_TEST__
#define __DEBUG__
//#define __MEMDUMP_WITHOUT_LINE_BREAK__
//#define __NO_REAL_FLASH__
//#define __FLASH_IN_THREAD__

#define AVM_REQUEST_VALUE_EPROM_DATA_READ 		0x0010
#define AVM_REQUEST_VALUE_EPROM_DATA_WRITE 		0x0011
#define AVM_REQUEST_LED					0x0020
#define AVM_REQUEST_INDEX_LED				1
#define AVM_REQUEST_VALUE_LED_ON			1
#define AVM_REQUEST_VALUE_LED_OFF			0

#define USB_REQ_AVM_EPROM_DATA_READ			AVM_REQUEST_VALUE_EPROM_DATA_READ
#define USB_REQ_AVM_EPROM_DATA_WRITE			AVM_REQUEST_VALUE_EPROM_DATA_WRITE
#define USB_REQ_AVM_LED					AVM_REQUEST_LED
#define USB_REQ_AVM_INDEX_LED				AVM_REQUEST_INDEX_LED
#define USB_REQ_AVM_VALUE_LED_ON			AVM_REQUEST_VALUE_LED_ON
#define USB_REQ_AVM_VALUE_LED_OFF			AVM_REQUEST_VALUE_LED_OFF

#define STATUS_CODE_MODULE_LOADED			30
#define STATUS_CODE_FLASH_IN_PROGRESS			31
#define STATUS_CODE_FLASH_SUCCESS			32
#define STATUS_CODE_ERROR_WRONG_DEVICE			33
#define STATUS_CODE_ERROR_MULTIPLE_DEVICES		34
#define STATUS_CODE_ERROR_NO_DEVICE_CTX			35
#define STATUS_CODE_ERROR_NO_THREAD			36
#define STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS	37
#define STATUS_CODE_ERROR_URB_SEND			38
#define STATUS_CODE_ERROR_CHECK_FLASHING		39

MODULE_LICENSE ("Proprietary");
MODULE_DESCRIPTION (DESCRIPTION);

int	Version		= 0;
int 	EncryptionType	= -1;
char	*SSID		= NULL;
char	*BSSID		= NULL;
int	DefaultKey	= -1;
char	*Key[4]		= {NULL, NULL, NULL, NULL};

MODULE_PARM (Version, "i");
MODULE_PARM (EncryptionType, "i");
MODULE_PARM (SSID, "s");
MODULE_PARM (BSSID, "s");
MODULE_PARM (DefaultKey, "i");
MODULE_PARM (Key, "1-4s");

MODULE_PARM_DESC (Version, "Version number");
MODULE_PARM_DESC (EncryptionType, "Encryption type (0-none, 1-WEB, 2-WPA)");
MODULE_PARM_DESC (SSID, "SSID");
MODULE_PARM_DESC (BSSID, "BSSID");
MODULE_PARM_DESC (DefaultKey, "Default Key (WEB)");
MODULE_PARM_DESC (Key, "Keys (WEB: 1-4, WPA: 1)");

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
typedef struct {
	struct usb_device 	*dev;
#ifdef __FLASH_IN_THREAD__
	long 			thread_id;
#endif
} dev_context_t, *dev_context_p;	

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static struct usb_device_id usbauthid [] = {
	{ USB_DEVICE(USB_VENDOR_ID, USB_DEVICE_ID), },
	{ }
};
MODULE_DEVICE_TABLE(usb, usbauthid);

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static void* usbauth_probe (struct usb_device *, unsigned int,
			    const struct usb_device_id *);
static void usbauth_disconnect (struct usb_device *, void *);

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
struct usb_driver usbauth = {
	.id_table 	= usbauthid,
	.name 		= MODULE_NAME,
	.probe 		= usbauth_probe,
	.disconnect 	= usbauth_disconnect,
};

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
dev_context_p 	usbauth_ctx = NULL;
#ifdef __FLASH_IN_THREAD__
static 		DECLARE_COMPLETION (exit_worker);
#endif
char  flash_status = STATUS_CODE_MODULE_LOADED;

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
void hex2byte(const char* source, char* dest, int len) {
	unsigned char temp;
	int  i;

	for (i=0; i<len; i+=2) {
		if (source[i] >= 65)
			temp = (source[i] - 'A' + 10) * 16;
		else
			temp = (source[i] - '0') * 16;
		if (source[i+1] >= 65)
			temp += source[i+1] - 'A' + 10;
		else
			temp += source[i+1] - '0';
	if (i) dest[i/2] = temp; else dest[0] = temp;
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __MEMDUMP_WITHOUT_LINE_BREAK__
void memdump_ugly(const void *mem, unsigned len) {

	unsigned count;
	unsigned char *data = (unsigned char*) mem;
	unsigned char *dbgstrhex = (unsigned char*)kmalloc(GFP_ATOMIC, (len*3)+1);
	unsigned char *dbgstrascii = (unsigned char*)kmalloc(GFP_ATOMIC, (len*3)+1);

	if ((dbgstrhex == NULL) || (dbgstrascii == NULL)) {
		printk(KERN_ERR MODULE_NAME ": memdump failed (no memory)!\n");
		return;
	}
	
	for (count=0; count<len; count++) {
#if 0
		if ((data[count] > 33) && (data[count] < 127))
			printk("%02x %2c\n", data[count], data[count]);
		else
			printk("%02x\n", data[count]);
#endif
		if ((data[count] > 33) && (data[count] < 127)) 
			{ sprintf(dbgstrascii+(count*3), " %2c", data[count]); }
		else 
			{ sprintf(dbgstrascii+(count*3), "    "); }
		sprintf(dbgstrhex+(count*3), " %02x", data[count]);
	}
	printk(KERN_INFO MODULE_NAME ":%s\n", dbgstrhex);	
	printk(KERN_INFO MODULE_NAME ":%s\n", dbgstrascii);
}	
#else
void memdump_nice(const void *mem, unsigned len, unsigned start) {
        unsigned        max, min, idx;
        unsigned char 	*data = (unsigned char*) mem;
        char            hex[50], chr[20];

        min = 0;
        while (min < len) {
                max = ((min + 16) > len ? len : min + 16);
                idx = 0;
                while ((min + idx) < max) {
                        sprintf (hex + 3 * idx, "%02x ", *data);
                        sprintf (chr + idx, "%c", ((' ' <= *data) &&
                                        (*data <= '~')) ? *data : '.');
                        ++idx;
                        ++data;
                }
                while (idx < 16) {
                        strcpy (hex + 3 * idx++, "   ");
                }
                printk (KERN_INFO MODULE_NAME ": %08x: %s  %s\n", min + start, hex, chr);
                min = max;
        }
}
#endif

void memdump(const void *mem, unsigned len, unsigned start) {
#ifdef __MEMDUMP_WITHOUT_LINE_BREAK__
	memdump_ugly(mem, len);
#else
	memdump_nice(mem, len, start);
#endif
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
void i32toStream(char *stream, int off, int value) {
	
	*(stream+off+0) = value & 0xFF;
	*(stream+off+1) = (value >> 8) & 0xFF;
	*(stream+off+2) = (value >> 16) & 0xFF;
	*(stream+off+3) = (value >> 24) & 0xFF;
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
void set_flash_status(char status) {
	static DECLARE_MUTEX(sem);
	
	down(&sem);
	if (flash_status == STATUS_CODE_ERROR_MULTIPLE_DEVICES) {
		goto UNLOCK;
	}
	flash_status = status;
UNLOCK:	
	up(&sem);
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
int parse_config(char *stream) {

	int off = 8, chksum = 0, counter = 0;
	
#ifdef __DEBUG__
	if (!Version) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid Version!\n");
		return 0;
	}
	if ((EncryptionType < 0) || (EncryptionType > 3)) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid Encryption Type!\n");
		return 0;
	}
	if ((SSID == NULL) || (strlen(SSID) > 32)) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid SSID!\n");
		return 0;
	}
	if ((BSSID == NULL) || (strlen(BSSID) != 12)) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid BSSID\n");
		return 0;
	}
	if ((EncryptionType == 1) && ((DefaultKey > 3) || DefaultKey < 0)) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid Default Key\n");
		return 0;
	}
	switch (EncryptionType) {
		case 1: for (counter=0; counter<4; counter++) {
				if (Key[counter] == NULL) {
					set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
					printk(KERN_ERR MODULE_NAME ": Missing WEB Key(s)\n");
					return 0;
				}
			}
			break;
		case 2:
		case 3: if (Key[0] == NULL) {
				set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
				printk(KERN_ERR MODULE_NAME ": No WPA Key\n");
				return 0;
			}
			break;
		default: 
			break;
	}
#else
	if ((!Version) || (EncryptionType < 0) || (EncryptionType > 3) || 
	    (SSID == NULL) || (strlen(SSID) > 32) || 
	    (BSSID == NULL) || (strlen(BSSID) != 12) || 
	    ((EncryptionType == 1) && ((DefaultKey > 3) || (DefaultKey < 0) || 
	     (Key[0] == NULL) || (Key[1] == NULL) || (Key[2] == NULL) || (Key[3] == NULL))) || 
	    (((EncryptionType == 2) || (EncryptionType == 3))  && ((Key[0] == NULL) || 
	     (strlen(Key[0]) < 8) || (strlen(Key[0]) > 63))) ) {
		set_flash_status(STATUS_CODE_ERROR_INVALID_MODULE_PARAMETERS);
		printk(KERN_ERR MODULE_NAME ": Invalid parameter(s)!\n");
		return 0;
	}
#endif
	
	stream[off++] = Version;					/*Version*/
	stream[off++] = strlen (SSID);					/*Length of SSID*/
	memcpy(stream+off, SSID, *(stream+off-1)); 			/*SSID*/ 
	off += *(stream+off-1); 			
	hex2byte(BSSID, stream+off, strlen(BSSID));			/*BSSID*/
	off += 6;
	stream[off++] = EncryptionType;					/*Encryption type*/
	switch (EncryptionType) {
		case 1:	stream[off++] = DefaultKey;			/*Default Key*/
			for (counter=0; counter < 4; counter++) {
				if (strlen(Key[counter])) {
					stream[off++] = strlen(Key[counter])/2;	/*Length of Web Keys*/
					hex2byte(Key[counter], stream+off, 
						 strlen(Key[counter]));	/*Web Keys*/
					off += *(stream+off-1);
				}
				else {
					stream[off++] = 0;
				}
			}
		       	break;
		case 2:
		case 3: stream[off++] = DefaultKey;			/*Default Key*/
			stream[off++] = strlen(Key[0]);			/*Length of WPA Key*/
			memcpy(stream+off, Key[0], *(stream+off-1));	/*WPA/WPA2 Key*/
			off += *(stream+off-1);
			break;
		default:
			break;
	}
	i32toStream(stream, 0, off);					/*Length*/
	memset(stream+4, 0, 4);
	for (counter=0; counter<off; counter++) {
		chksum += stream[counter];
	}
	i32toStream(stream, 4, chksum);					/*Check sum*/
	return off;	
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
int flash_device(void) {

	unsigned char instream[300], outstream[300];
	int length = 0, ret, count;
	dev_context_p pdc;

	pdc = usbauth_ctx;

#ifdef __DEBUG__
	/*Get flash ROM of device*/
	for (count=0; count<300; count++) {	
		if ((ret = usb_control_msg(pdc->dev, usb_rcvctrlpipe(pdc->dev, 0), 
				USB_REQ_AVM_EPROM_DATA_READ, USB_DIR_IN | USB_TYPE_VENDOR | 
				USB_RECIP_DEVICE, 0, count, &instream[count], 1, 5*HZ)) < 0) {
			printk(KERN_ERR MODULE_NAME ": Could not read from device!\n");
			break;
		}
	}
	if (count == 300) memdump(instream, 300, 0);
#endif

	/*Parse WLAN params to stream*/
	if (!(length = parse_config(outstream))) {
		return 1;
	}

#ifdef __DEBUG__
	printk(KERN_INFO MODULE_NAME ": Stream length: %d\n", length);
	memdump(outstream, length, 0);
#endif
	
#ifndef __NO_REAL_FLASH__
	/*Flash ROM*/
	for (count=0; count<length; count++) {
		if ((ret = usb_control_msg(pdc->dev, usb_sndctrlpipe(pdc->dev, 0), 
				USB_REQ_AVM_EPROM_DATA_WRITE, USB_DIR_OUT | USB_TYPE_VENDOR |
				USB_RECIP_DEVICE, outstream[count], count, NULL, 0,  5*HZ)) < 0) {
			printk(KERN_ERR MODULE_NAME ": Could not flash device!\n");
			set_flash_status(STATUS_CODE_ERROR_URB_SEND);
			return 1;
		}
	}
	printk(KERN_INFO MODULE_NAME ": Device flashed successfully.\n");
#else
	printk(KERN_INFO MODULE_NAME ": 'No Real Flash Mode' activated.\n");
#endif

	/*Get flash ROM of device*/
	for (count=0; count<300; count++) {	
		if ((ret = usb_control_msg(pdc->dev, usb_rcvctrlpipe(pdc->dev, 0), 
				USB_REQ_AVM_EPROM_DATA_READ, USB_DIR_IN | USB_TYPE_VENDOR | 
				USB_RECIP_DEVICE, 0, count, &instream[count], 1, 5*HZ)) < 0) {
			printk(KERN_ERR MODULE_NAME ": Could not read from device!\n");
			break;
		}
	}
#ifdef __DEBUG__
	if (count == 300) memdump(instream, 300, 0);
#endif

	/*Check flash ROM*/
	for (count=0; count<length; count++) {
		if (instream[count] != outstream[count]) {
			set_flash_status(STATUS_CODE_ERROR_CHECK_FLASHING);
			printk(KERN_ERR MODULE_NAME ": Check of flashing failed!\n");
			return 1;
		}
	}

	set_flash_status(STATUS_CODE_FLASH_SUCCESS);

	/*Turn on LED*/
	if ((ret = usb_control_msg(pdc->dev, usb_sndctrlpipe(pdc->dev, 0), 
			USB_REQ_AVM_LED, USB_DIR_OUT | USB_TYPE_VENDOR |
			USB_RECIP_DEVICE, USB_REQ_AVM_VALUE_LED_ON, 
			USB_REQ_AVM_INDEX_LED, NULL, 0,  5*HZ)) < 0) {
		printk(KERN_ERR MODULE_NAME ": Could not set LED!\n");
	}

	return 0;
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
#ifdef __STATUS_TEST__
void status_test(void) {

	dev_context_p pdc;
	__u16 *status = kmalloc (sizeof(__u16), GFP_KERNEL);

	pdc = usbauth_ctx;
	
	if (usb_control_msg(pdc->dev, usb_rcvctrlpipe(pdc->dev, 0), USB_REQ_GET_STATUS,
				 USB_DIR_IN | USB_TYPE_STANDARD | USB_RECIP_INTERFACE,
				0, 0, status, sizeof(*status), 55555*HZ) < 0) {
		printk(KERN_ERR MODULE_NAME ": Could not determine device status,\n");
	}
	else {
		printk(KERN_INFO MODULE_NAME ": Device status: %x\n", *status);
	}

	kfree (status);
}
#endif

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
#ifdef __DEBUG__
void print_params(void) {

	int counter;

	printk(KERN_INFO MODULE_NAME ": Version: %d\n", Version);
	printk(KERN_INFO MODULE_NAME ": SSID: %s\n", SSID);
	printk(KERN_INFO MODULE_NAME ": BSSID: %s\n", BSSID);
	printk(KERN_INFO MODULE_NAME ": Encryption type: %d\n", EncryptionType);
	printk(KERN_INFO MODULE_NAME ": Default key: %d\n", DefaultKey);
	for (counter=0; counter<4; counter++)
		printk(KERN_INFO MODULE_NAME ": Key #%d: %s\n", counter, Key[counter]);
}
#endif

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
#ifdef __FLASH_IN_THREAD__
static int worker_thread (void * arg) {

	daemonize ();

# ifdef __DEBUG__
	print_params();
# endif
# ifdef __STATUS_TEST__
	status_test();
# endif	

	flash_device();
	
	complete_and_exit (&exit_worker, 0);
	return 0;
}
#endif

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
int proc_read_status(char *buf, char **start, off_t offset, 
		     int count, int *eof, void *data) {
	

	sprintf(buf, "%d\n", flash_status);
	*eof = 1;
	
	return 3;
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static void* usbauth_probe (struct usb_device *dev,
			    unsigned int ifnum,
			    const struct usb_device_id *id) {
	
	dev_context_p pdc;
#ifdef __FLASH_IN_THREAD__
	long thread_id;
#endif
	
	set_flash_status(STATUS_CODE_FLASH_IN_PROGRESS);
	
	if ((dev->descriptor.idVendor != USB_VENDOR_ID) || 
		(dev->descriptor.idProduct != USB_DEVICE_ID)) { 
	set_flash_status(STATUS_CODE_ERROR_WRONG_DEVICE);
	FAILED:
		printk(KERN_ERR MODULE_NAME ": Probe function failed!\n");
		return NULL;
	} 
	
	printk(KERN_INFO MODULE_NAME ": Got device: Vender = 0x%4.4x, Product = 0x%4.4x, Interface = %d\n",
					dev->descriptor.idVendor, dev->descriptor.idProduct, ifnum);

	if (usbauth_ctx != NULL) {
		set_flash_status(STATUS_CODE_ERROR_MULTIPLE_DEVICES);
		printk(KERN_ERR MODULE_NAME ": Only one device is supported!\n");
		goto FAILED;
	}
	
	if (NULL == (pdc = (dev_context_p) kmalloc (sizeof(pdc), GFP_ATOMIC))) {
		set_flash_status(STATUS_CODE_ERROR_NO_DEVICE_CTX);
		printk(KERN_ERR MODULE_NAME ": Could not allocate device context!\n");
		goto FAILED;
	}

	usbauth_ctx = pdc;
	pdc->dev = dev;
	
#ifdef __FLASH_IN_THREAD__
	if (0 == (thread_id = kernel_thread (worker_thread, NULL, CLONE_KERNEL))) {
		set_flash_status(STATUS_CODE_ERROR_NO_THREAD);
		printk(KERN_ERR MODULE_NAME ": Could not create worker thread!\n");
		kfree (usbauth_ctx); usbauth_ctx = NULL;
		goto FAILED;
	}

	pdc->thread_id = thread_id;
#else
# ifdef __DEBUG__
	print_params();
# endif
# ifdef __STATUS_TEST__
	status_test();
# endif
	flash_device();
#endif
		
	return pdc;
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static void usbauth_disconnect (struct usb_device * dev, void * ptr) {

	kfree(usbauth_ctx); usbauth_ctx = NULL;
#ifdef __FLASH_IN_THREAD__
	wait_for_completion (&exit_worker);
#endif
	printk(KERN_INFO MODULE_NAME ": Disconnect for Interface %d.\n", dev->devnum);
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static int __init usbauth_init (void) {
	
	printk(KERN_INFO MODULE_NAME ": %s, Version %s\n", DESCRIPTION, VERSION);
	create_proc_read_entry("driver/usbauth", 0, NULL, proc_read_status, NULL);
	if (usb_register(&usbauth)) {
		printk (KERN_ERR MODULE_NAME ": Unable to register usb driver\n");
		return -EIO;
	}

	return 0;
}

/*-------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------*/
static void __exit usbauth_exit (void) {

	usb_deregister(&usbauth);
	remove_proc_entry("driver/usbauth", NULL);
	printk (KERN_INFO MODULE_NAME ": %s removed.\n", DESCRIPTION);
}

module_init(usbauth_init);
module_exit(usbauth_exit);
