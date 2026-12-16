
#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/avm_pa.h>
#include <linux/avm_pa_intern.h>
#include <linux/avm_pa_hw.h>
#include <linux/avm_pa_ifx_multiplexer.h>

/*------------------------------------------------------------------------------------------*\
 * AVM PA multiplexer
\*------------------------------------------------------------------------------------------*/
static struct avm_pa_multiplexer_session {
    struct list_head list;
    struct avm_hardware_pa_instance *hw_pa_instance; 	/* identifiziert den HW_PA von dem die Session verarbeitet wird */
    struct avm_pa_session *avm_session;
};

static int avm_pa_multiplexer_add_session(struct avm_pa_session *avm_session);
static int avm_pa_multiplexer_remove_session(struct avm_pa_session *avm_session);

static void avm_pa_multiplexer_remove_all_sessions( struct avm_hardware_pa_instance *hw_pa_instance );

static struct avm_hardware_pa avm_pa_multiplexer = {
   .add_session = avm_pa_multiplexer_add_session,
   .remove_session = avm_pa_multiplexer_remove_session
};

struct list_head avm_pa_multiplexer_session_list; // list of established PA sessions
struct list_head avm_pa_multiplexer_hw_pa_list;   // list of established PA sessions

#define PROC_BUFF_LEN 1024
char proc_buff[PROC_BUFF_LEN];
static int proc_read_avm_pa_ifx_multiplexer(char *page, char **start __attribute__ ((unused)),
		off_t off, int count __attribute__ ((unused)), int *eof, void *data __attribute__ ((unused)));
static int proc_write_avm_pa_ifx_multiplexer(struct file *file __attribute__ ((unused)), const char *buf,
		unsigned long count __attribute__ ((unused)), void *data __attribute__ ((unused)));
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avm_pa_multiplexer_init(void){
	struct proc_dir_entry *proc_entry;

    INIT_LIST_HEAD( &avm_pa_multiplexer_session_list );
    INIT_LIST_HEAD( &avm_pa_multiplexer_hw_pa_list );
    avm_pa_register_hardware_pa( &avm_pa_multiplexer );


	printk(KERN_ERR "[%s] start \n", __func__);
	proc_entry = create_proc_entry("avm_pa_ifx_multiplexer", 0, NULL);
	if (proc_entry) {
		proc_entry->read_proc = proc_read_avm_pa_ifx_multiplexer;
		proc_entry->write_proc = proc_write_avm_pa_ifx_multiplexer;
	}
	printk(KERN_ERR "[%s] init complete \n", __func__);
}
EXPORT_SYMBOL(avm_pa_multiplexer_init);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void avm_pa_multiplexer_register_instance( struct avm_hardware_pa_instance *hw_pa_instance ) {
		printk(KERN_ERR "[%s] add:%pF, remove:%pF\n", __FUNCTION__, hw_pa_instance->add_session, hw_pa_instance->remove_session );
		hw_pa_instance->features &= ~HW_PA_DISABLED;
        INIT_LIST_HEAD( &(hw_pa_instance->list) );
        list_add_tail( &(hw_pa_instance->list), &avm_pa_multiplexer_hw_pa_list );
}

EXPORT_SYMBOL(avm_pa_multiplexer_register_instance);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

void avm_pa_multiplexer_unregister_instance( struct avm_hardware_pa_instance *hw_pa_instance ) {
		printk(KERN_ERR "[%s] add:%pF, remove:%pF\n", __FUNCTION__, hw_pa_instance->add_session, hw_pa_instance->remove_session );
		hw_pa_instance->features |= HW_PA_DISABLED;
        list_del( &(hw_pa_instance->list));
        avm_pa_multiplexer_remove_all_sessions( hw_pa_instance );
}

EXPORT_SYMBOL(avm_pa_multiplexer_unregister_instance);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/


static int avm_pa_multiplexer_add_session(struct avm_pa_session *avm_session){
		struct avm_hardware_pa_instance *hw_pa_instance = NULL;
		struct avm_pa_multiplexer_session *new_session = NULL;

		list_for_each_entry( hw_pa_instance, &avm_pa_multiplexer_hw_pa_list, list ) {

			if ( ( !(hw_pa_instance->features & HW_PA_DISABLED) ) &&
				     hw_pa_instance->add_session(avm_session) == AVM_PA_TX_SESSION_ADDED )
			{

				new_session = kzalloc(sizeof(struct avm_pa_multiplexer_session), GFP_KERNEL);
				if ( !new_session ){
					// out of mem handling
					hw_pa_instance->remove_session( avm_session );
					return AVM_PA_TX_ERROR_SESSION;
				}

				new_session->hw_pa_instance = hw_pa_instance;
				new_session->avm_session = avm_session;

				INIT_LIST_HEAD(&(new_session->list));
				list_add_tail(&(new_session->list), &avm_pa_multiplexer_session_list);
				// printk(KERN_DEBUG "[%s] handle=%d successful with %pF: hw_session=%p\n", __FUNCTION__, avm_session->session_handle, hw_pa_instance->add_session, avm_session->hw_session);
				return AVM_PA_TX_SESSION_ADDED;
			}
		}

        return AVM_PA_TX_ERROR_SESSION;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int avm_pa_multiplexer_remove_session( struct avm_pa_session *avm_session ){
	int status = AVM_PA_TX_ERROR_SESSION;
	struct avm_pa_multiplexer_session *multiplexer_session = NULL;
	struct avm_pa_multiplexer_session *next_multiplexer_session = NULL;
    list_for_each_entry_safe(multiplexer_session, next_multiplexer_session, &avm_pa_multiplexer_session_list, list) {
        if( multiplexer_session->avm_session == avm_session ){
            list_del(&(multiplexer_session->list));
            break;
        }
    }

    if( &(multiplexer_session->list) != &avm_pa_multiplexer_session_list ){
       	// printk(KERN_DEBUG "[%s] remove session %p with %pF\n", __func__, multiplexer_session->avm_session->hw_session, multiplexer_session->hw_pa_instance->remove_session );
    	multiplexer_session->hw_pa_instance->remove_session( multiplexer_session->avm_session );
    	kfree(multiplexer_session);
    	status = AVM_PA_TX_OK;
    }
    return status;
}

/*------------------------------------------------------------------------------------------*\
 * Remove all Sessions dedicated to hw_pa_instance
\*------------------------------------------------------------------------------------------*/
static void avm_pa_multiplexer_remove_all_sessions( struct avm_hardware_pa_instance *hw_pa_instance ){
	struct avm_pa_multiplexer_session *multiplexer_session = NULL;
	struct avm_pa_multiplexer_session *next_multiplexer_session = NULL;

	printk(KERN_ERR "[%s] \n", __FUNCTION__);
    list_for_each_entry_safe(multiplexer_session, next_multiplexer_session, &avm_pa_multiplexer_session_list, list) {
        if( multiplexer_session->hw_pa_instance == hw_pa_instance ){
            list_del( &(multiplexer_session->list) );
            printk(KERN_ERR "[%s] remove %p\n", __FUNCTION__, multiplexer_session);
            multiplexer_session->hw_pa_instance->remove_session( multiplexer_session->avm_session );
            printk(KERN_ERR "[%s] returned from  %pF\n", __FUNCTION__, multiplexer_session->hw_pa_instance->remove_session );
            kfree(multiplexer_session);
            printk(KERN_ERR "[%s] multiplexer_session freed %p\n", __FUNCTION__, multiplexer_session);
        }
    }

	printk(KERN_ERR "[%s] done\n", __FUNCTION__);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int proc_write_avm_pa_ifx_multiplexer(struct file *file __attribute__ ((unused)),
		const char *buf, unsigned long count __attribute__ ((unused)),
		void *data __attribute__ ((unused))) {
	int len;
	int parse_res;
	int pa_nr;
	int enable;
	int i = 0;
	struct avm_hardware_pa_instance *hw_pa_instance = NULL;

	len = sizeof(proc_buff) < count ? sizeof(proc_buff) - 1 : count;
	len = len - copy_from_user(proc_buff, buf, len);
	proc_buff[len] = 0;

    parse_res = sscanf(proc_buff, "enable %d", &pa_nr);
    if ( parse_res == 1) {
    	enable = 1;
    }
    else {
    	parse_res = sscanf(proc_buff, "disable %d", &pa_nr);
    	if ( parse_res == 1){
    		enable = 0;
    	}
    	else {
    		// weder enabel noch disable
    		return count;
    	}
    }

	list_for_each_entry( hw_pa_instance, &avm_pa_multiplexer_hw_pa_list, list ) {
		if (i == pa_nr ){
			if (enable)
				hw_pa_instance->features &= ~HW_PA_DISABLED;
			else
				hw_pa_instance->features |= HW_PA_DISABLED;
		}
		i++;
	}

	return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

static int proc_read_avm_pa_ifx_multiplexer(char *page, char **start __attribute__ ((unused)),
		off_t off, int count __attribute__ ((unused)), int *eof,
		void *data __attribute__ ((unused))) {

	struct avm_hardware_pa_instance *hw_pa_instance = NULL;
	int len = 0;
	int i = 0;

	list_for_each_entry( hw_pa_instance, &avm_pa_multiplexer_hw_pa_list, list ) {
		if ( hw_pa_instance ){
			len += sprintf(page + len, "[%d] %s: {%s}\n", i, hw_pa_instance->name, (hw_pa_instance->features &  HW_PA_DISABLED)?"disabled":"enabled" );
			len += sprintf(page + len, "           add: %pF\n", hw_pa_instance->add_session );
			len += sprintf(page + len, "           del: %pF\n", hw_pa_instance->remove_session );
			len += sprintf(page + len, "\n");
			i++;
		}
	}

	*eof = 1;
	return len;
}

