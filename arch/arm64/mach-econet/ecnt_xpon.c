// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/if_vlan.h>
#include <linux/netdevice.h>
#include <net/xfrm.h>

#include <asm/io.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */
#define EPON_BASE_OFFSET 0x6000
#define GPON_BASE_OFFSET 0x4000

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
#define XGPON_BASE_OFFSET 0x5000
#endif

#define BASE_RANGE 0x1000

#define XPON_MAC_INT_MAX_NUM (2)
#define AES_BLOCK_SIZE 16
#define AES_CMAC_KEY_LEN 16
#define CMAC_TLEN 16
#define AES_ECB_KEY_LEN 16
#define VLAN_HLEN 4
#if HZ == 100
#define JIFFIES_PADDING "0ms"
#else
#define JIFFIES_PADDING ""
#endif

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_xpon_str {
	struct device *dev;
	void __iomem *gpon_base;
	void __iomem *epon_base;
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	void __iomem *xgpon_base;
#endif
	int xpon_irq[XPON_MAC_INT_MAX_NUM];
};

struct net_bridge_port;

typedef int (*TimerCallback)(void *param);

typedef struct _timer_list {
	struct timeval time; // time when expire
	TimerCallback cb; /*Timer callback function*/
	void *param; /*callback function param*/
	uint32_t interval; /*save interval for period timer*/
	int timerid; /*timer ID*/
	int PeriodFlag; /*Period Timer Flag*/
	char timername[16]; /*timer name*/
	struct _timer_list *next; /*next point of timer list*/
} timer_list;

typedef enum {
	SETUP_CMAC,
	SETUP_ECB,
	FREE_KEY
} gpon_aes_op_type;

typedef int (*update_flow_func_t)(void *entry);

struct entry_operation_t {
	struct list_head *list;
	struct rcu_head *rcu;
	rcu_callback_t func;
	void *entry;
	update_flow_func_t update_flow_func;
};

enum entry_operation {
	DELETE,
	UPDATE
};

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
struct ecnt_xpon_str *ecnt_xpon = NULL;

static const struct of_device_id ecnt_xpon_of_id[] = {
	{ .compatible = "econet,ecnt-xpon" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, ecnt_xpon_of_id);
/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */
extern void br_forward(struct net_bridge_port *to, struct sk_buff *skb, bool local_rcv, bool local_orig);
/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/*****************************************************************
 ****  N P    S C U    a c c e s s ********************************
 ******************************************************************/
u32 get_gpon_data(u32 reg)
{
	return readl(ecnt_xpon->gpon_base + reg);
}
u32 get_epon_data(u32 reg)
{
	return readl(ecnt_xpon->epon_base + reg);
}

void set_gpon_data(u32 reg, u32 val)
{
	writel(val, ecnt_xpon->gpon_base + reg);
}

void set_epon_data(u32 reg, u32 val)
{
	writel(val, ecnt_xpon->epon_base + reg);
}

u32 read_gpon_data(u32 reg)
{
	reg = reg - GPON_BASE_OFFSET;
	return get_gpon_data(reg);
}

u32 read_epon_data(u32 reg)
{
	reg = reg - EPON_BASE_OFFSET;
	return get_epon_data(reg);
}

void write_gpon_data(u32 reg, u32 val)
{
	reg = reg - GPON_BASE_OFFSET;
	set_gpon_data(reg, val);
}

void write_epon_data(u32 reg, u32 val)
{
	reg = reg - EPON_BASE_OFFSET;
	set_epon_data(reg, val);
}

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
/*****************/
u32 get_xgpon_data(u32 reg)
{
	return readl(ecnt_xpon->xgpon_base + reg);
}

void set_xgpon_data(u32 reg, u32 val)
{
	writel(val, ecnt_xpon->xgpon_base + reg);
}

void write_xgpon_data(u32 reg, u32 val)
{
	reg = reg - XGPON_BASE_OFFSET;
	set_xgpon_data(reg, val);
}
u32 read_xgpon_data(u32 reg)
{
	reg = reg - XGPON_BASE_OFFSET;
	return get_xgpon_data(reg);
}
#endif

/* APIs */
u32 get_xpon_data(u32 reg)
{
	if ((GPON_BASE_OFFSET <= reg) && (reg < (GPON_BASE_OFFSET + BASE_RANGE)))
		return read_gpon_data(reg);
	else if ((EPON_BASE_OFFSET <= reg) && (reg < (EPON_BASE_OFFSET + BASE_RANGE)))
		return read_epon_data(reg);
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	else if ((XGPON_BASE_OFFSET <= reg) && (reg < (XGPON_BASE_OFFSET + BASE_RANGE)))
		return read_xgpon_data(reg);
#endif
	else
		printk("\nxpon(%s) (%d)get reg error, reg=0x%08X\n", __func__, __LINE__, reg);

	return 0;
}
EXPORT_SYMBOL(get_xpon_data);

void set_xpon_data(u32 reg, u32 val)
{
	if ((GPON_BASE_OFFSET <= reg) && (reg < (GPON_BASE_OFFSET + BASE_RANGE)))
		write_gpon_data(reg, val);
	else if ((EPON_BASE_OFFSET <= reg) && (reg < (EPON_BASE_OFFSET + BASE_RANGE)))
		write_epon_data(reg, val);
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	else if ((XGPON_BASE_OFFSET <= reg) && (reg < (XGPON_BASE_OFFSET + BASE_RANGE)))
		write_xgpon_data(reg, val);
#endif
	else
		printk("\nxpon(%s) (%d)set reg error, reg=0x%08X\n", __func__, __LINE__, reg);
}
EXPORT_SYMBOL(set_xpon_data);

static int ecnt_xpon_drv_probe(struct platform_device *pdev)
{
	struct resource *res = NULL;
	int irq_idx = 0;
	int irq = -1;

	if (!pdev->dev.of_node) {
		dev_err(&pdev->dev, "No xpon DT node found");
		return -EINVAL;
	}

	ecnt_xpon = devm_kzalloc(&pdev->dev, sizeof(struct ecnt_xpon_str), GFP_KERNEL);
	if (!ecnt_xpon)
		return -ENOMEM;

	platform_set_drvdata(pdev, ecnt_xpon);

	/* get GPON MAC base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	ecnt_xpon->gpon_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xpon->gpon_base))
		return PTR_ERR(ecnt_xpon->gpon_base);

	/* get EPON MAC base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 1);
	ecnt_xpon->epon_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xpon->epon_base))
		return PTR_ERR(ecnt_xpon->epon_base);

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	/* get XGPON MAC base address */
	res = platform_get_resource(pdev, IORESOURCE_MEM, 2);
	ecnt_xpon->xgpon_base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR(ecnt_xpon->xgpon_base))
		return PTR_ERR(ecnt_xpon->xgpon_base);
#endif

	ecnt_xpon->dev = &pdev->dev;

	/* get irq num */
	for (irq_idx = 0; irq_idx < XPON_MAC_INT_MAX_NUM; irq_idx++) {
		irq = platform_get_irq(pdev, irq_idx);
		if (irq <= 0)
			return irq;
		ecnt_xpon->xpon_irq[irq_idx] = irq;
		// debug by da
		printk("irq-%d: %d ", irq_idx, irq);
	}
#if 0
	printk("[xpon] res->name:%s\n", res->name);
	printk("[xpon] res->start:0x%llx ===\n", res->start);
	printk("[xpon] res->end:0x%llx ===\n", res->end);
	printk("[xpon] ecnt_xpon->base:0x%lx\n", (unsigned long)ecnt_xpon->base);
#endif

	return 0;
}

int get_xpon_irq(int index)
{
	return ecnt_xpon->xpon_irq[index];
}

EXPORT_SYMBOL(get_xpon_irq);

struct device *get_xpon_dev(void)
{
	if ((ecnt_xpon) && (ecnt_xpon->dev))
		return ecnt_xpon->dev;
	else
		return NULL;
}

EXPORT_SYMBOL(get_xpon_dev);
static int ecnt_xpon_drv_remove(struct platform_device *pdev)
{
	return 0;
}

void xpon_br_forward(struct net_device *dev, struct sk_buff *skb)
{
	if (dev->rx_handler_data)
		br_forward((struct net_bridge_port *)dev->rx_handler_data, skb, false, false);
	else
		kfree_skb(skb);

	return;
}
EXPORT_SYMBOL(xpon_br_forward);

/*______________________________________________________________________________
**	function name
**		gpon_aes_security_manage
**	description:
**		Unified function to manage AES security operations including setup and cleanup.
**	parameters:
**		op_type: Operation type ( SETUP_CMAC, SETUP_ECB, FREE_KEY )
**		tfm: Pointer to the crypto transform (used for FREE_KEY operation)
**		algo_name: Name of the cipher algorithm to use (e.g., "aes")
**	return:
**		Pointer to crypto transform (for setup operations)
**		NULL: Failure
**		For FREE_KEY operation, returns void (no return value)
**	call:
**		crypto_alloc_cipher, crypto_free_cipher
**	revision:
**		v1.0
**____________________________________________________________________________*/
void *gpon_aes_security_manage(gpon_aes_op_type op_type, void *tfm, const char *algo_name)
{
	void *result = NULL;

	switch (op_type) {
	case SETUP_CMAC:
		result = (void *)crypto_alloc_cipher(algo_name, 0, CRYPTO_ALG_ASYNC);
		if (IS_ERR(result)) {
			printk("[%s:%d %lu" JIFFIES_PADDING "]: failed to load transform for AES CMAC\n",
			       __func__, __LINE__, jiffies);
			return NULL;
		}
		return result;

	case SETUP_ECB:
		result = (void *)crypto_alloc_cipher(algo_name, 0, CRYPTO_ALG_TYPE_CIPHER);
		if (IS_ERR(result)) {
			printk("[%s:%d %lu" JIFFIES_PADDING "]: failed to load transform for AES ECB\n",
			       __func__, __LINE__, jiffies);
			return NULL;
		}
		return result;

	case FREE_KEY:
		if (tfm) {
			crypto_free_cipher((struct crypto_cipher *)tfm);
		}
		return NULL; // No return value for FREE_KEY operation

	default:
		printk("[%s:%d %lu" JIFFIES_PADDING "]: Invalid operation type\n",
		       __func__, __LINE__, jiffies);
		return NULL;
	}
}
EXPORT_SYMBOL(gpon_aes_security_manage);

// Combined function to handle both delete and update operations
void manage_entry(enum entry_operation op_type, struct entry_operation_t *operation)
{
	if (op_type == DELETE) {
		// Check if list is not null
		if (operation->list == NULL) {
			printk(KERN_WARNING "List is NULL.\n");
			return;
		}

		// Check if RCU head and callback function are not NULL
		if (operation->rcu == NULL || operation->func == NULL) {
			printk(KERN_WARNING "RCU head or callback function is NULL.\n");
			return;
		}

		// Check if the list is not empty
		if (list_empty(operation->list)) {
			printk(KERN_WARNING "List is empty.\n");
			return;
		}

		// Perform delete operation
		list_del_rcu(operation->list);
		call_rcu(operation->rcu, operation->func);

	} else if (op_type == UPDATE) {
		// Check if entry is not NULL
		if (operation->entry == NULL) {
			printk(KERN_WARNING "Entry is NULL.\n");
			return;
		}
		// Perform update operation
		list_del_rcu(operation->list);

		// Call update function
		operation->update_flow_func(operation->entry);

		// Schedule RCU callback
		call_rcu(operation->rcu, operation->func);
	}
}
EXPORT_SYMBOL(manage_entry);

/*______________________________________________________________________________
**	function name
**		gf_mulx
**	description:
**		the algorithms needed by the enctyption  aes_128_cmac_vector
**	parameters:
**		none
**	global:
**		None
**	return:
**		none
**	call:
**		None
**	revision:
**		v1.0
**____________________________________________________________________________*/
static void gf_mulx(u8 *pad)
{
	int i = 0, carry = 0;

	carry = pad[0] & 0x80;
	for (i = 0; i < AES_BLOCK_SIZE - 1; i++)
		pad[i] = (pad[i] << 1) | (pad[i + 1] >> 7);

	pad[AES_BLOCK_SIZE - 1] <<= 1;
	if (carry)
		pad[AES_BLOCK_SIZE - 1] ^= 0x87;
}

/******************************************************************************
 * omac1_aes_128_vector - One-Key CBC MAC (OMAC1) hash with AES-128
 * @key: 128-bit key for the hash operation
 * @num_elem: Number of elements in the data vector
 * @addr: Pointers to the data areas
 * @len: Lengths of the data blocks
 * @mac: Buffer for MAC (128 bits, i.e., 16 bytes)
 * Returns: 0 on success, -1 on failure
 *
 * This is a mode for using block cipher (AES in this case) for authentication.
 * OMAC1 was standardized with the name CMAC by NIST in a Special Publication
 * (SP) 800-38B.
 ******************************************************************************/
int aes_128_cmac_vector(void *tfm, const u8 *key, size_t num_elem,
			const u8 *addr[], const size_t *len, u8 *mac)
{
	u8 cbc[AES_BLOCK_SIZE] = { 0 }, pad[AES_BLOCK_SIZE] = { 0 };
	const u8 *pos = NULL, *end = NULL;
	size_t i, e, left, total_len;
	int ret = 0;

	struct crypto_cipher *tfmp = (struct crypto_cipher *)tfm;
	ret = crypto_cipher_setkey(tfmp, key, AES_CMAC_KEY_LEN);

	if (ret) {
		printk("[%s:%d %lu" JIFFIES_PADDING "]: failed to set key for AES CMAC\n", __func__, __LINE__, jiffies);
		return -1;
	}
	memset(cbc, 0, AES_BLOCK_SIZE);

	total_len = 0;
	for (e = 0; e < num_elem; e++)
		total_len += len[e];
	left = total_len;

	e = 0;
	pos = addr[0];
	end = pos + len[0];

	while (left >= AES_BLOCK_SIZE) {
		for (i = 0; i < AES_BLOCK_SIZE; i++) {
			cbc[i] ^= *pos++;
			if (pos >= end) {
				e++;
				pos = addr[e];
				end = pos + len[e];
			}
		}
		if (left > AES_BLOCK_SIZE) {
			crypto_cipher_encrypt_one(tfmp, cbc, cbc);
		}
		left -= AES_BLOCK_SIZE;
	}

	memset(pad, 0, AES_BLOCK_SIZE);
	crypto_cipher_encrypt_one(tfmp, pad, pad);
	gf_mulx(pad);

	if (left || total_len == 0) {
		for (i = 0; i < left; i++) {
			cbc[i] ^= *pos++;
			if (pos >= end) {
				e++;
				pos = addr[e];
				end = pos + len[e];
			}
		}
		cbc[left] ^= 0x80;
		gf_mulx(pad);
	}

	for (i = 0; i < AES_BLOCK_SIZE; i++)
		pad[i] ^= cbc[i];

	crypto_cipher_encrypt_one(tfmp, pad, pad);
	memcpy(mac, pad, CMAC_TLEN);
	return 0;
}
EXPORT_SYMBOL(aes_128_cmac_vector);

/*______________________________________________________________________________
**	function name
**		gpon_aes_ecb_encrypt
**	description:
**		encrypt data by aes
**	parameters:
**		none
**	global:
**		None
**	return:
**		0: ok
**		-ohter: failure.
**	call:
**		crypto_cipher_setkey
**		crypto_cipher_encrypt_one
**	revision:
**		v1.0
**____________________________________________________________________________*/
int gpon_aes_ecb_encrypt(void *tfm, const u8 *key, const u8 *data, size_t data_len, u8 *mac)
{
	struct crypto_cipher *tfmp = (struct crypto_cipher *)tfm;
	if (crypto_cipher_setkey(tfmp, key, AES_ECB_KEY_LEN)) {
		printk("[%s:%d %lu" JIFFIES_PADDING "]: failed to set key for AES ECB\n", __func__, __LINE__, jiffies);
		return -1;
	}
	crypto_cipher_encrypt_one(tfmp, mac, data);

	return 0;
}
EXPORT_SYMBOL(gpon_aes_ecb_encrypt);

/*______________________________________________________________________________
**	function name
**		gpon_aes_ecb_decrypt
**	description:
**		decrypt data by aes
**	parameters:
**		none
**	global:
**		None
**	return:
**		0: ok
**		-ohter: failure.
**	call:
**		crypto_cipher_setkey
**		crypto_cipher_decrypt_one
**	revision:
**		v1.0
**____________________________________________________________________________*/
int gpon_aes_ecb_decrypt(void *tfm, const u8 *key, const u8 *data, size_t data_len, u8 *mac)
{
	struct crypto_cipher *tfmp = (struct crypto_cipher *)tfm;
	if (crypto_cipher_setkey(tfmp, key, AES_ECB_KEY_LEN)) {
		printk("[%s:%d %lu" JIFFIES_PADDING "]: failed to set key for AES ECB\n", __func__, __LINE__, jiffies);
		return -1;
	}
	crypto_cipher_decrypt_one(tfmp, mac, data);
	return 0;
}
EXPORT_SYMBOL(gpon_aes_ecb_decrypt);

/************************************************************************
 *      P L A T F O R M   D R I V E R S   D E C L A R A T I O N S
 *************************************************************************
 */
static struct platform_driver ecnt_xpon_driver = {
	.probe = ecnt_xpon_drv_probe,
	.remove = ecnt_xpon_drv_remove,
	.driver = {
		.name = "ecnt-xpon",
		.of_match_table = ecnt_xpon_of_id },
};
module_platform_driver(ecnt_xpon_driver);

MODULE_DESCRIPTION("EcoNet XPON Driver");
