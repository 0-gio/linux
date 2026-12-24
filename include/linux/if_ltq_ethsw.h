#ifndef _LINUX_IF_LTQ_ETHSW_H
#define _LINUX_IF_LTQ_ETHSW_H

extern struct sk_buff *(*ethsw_handle_frame_hook)(struct sk_buff *);

#endif /* _LINUX_IF_LTQ_ETHSW_H */
