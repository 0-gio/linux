#ifndef _ASM_X86_PCI_H
#define _ASM_X86_PCI_H

#include <linux/mm.h> /* for struct page */
#include <linux/types.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <asm/scatterlist.h>
#include <asm/io.h>
#include <asm/x86_init.h>

#ifdef __KERNEL__

struct pci_sysdata {
	int		domain;		/* PCI domain */
	int		node;		/* NUMA node */
#ifdef CONFIG_ACPI
	void		*acpi;		/* ACPI-specific data */
#endif
#ifdef CONFIG_X86_64
	void		*iommu;		/* IOMMU private data */
#endif
};

extern int pci_routeirq;
extern int noioapicquirk;
extern int noioapicreroute;

/* scan a bus after allocating a pci_sysdata for it */
extern struct pci_bus *pci_scan_bus_on_node(int busno, struct pci_ops *ops,
					    int node);
extern struct pci_bus *pci_scan_bus_with_sysdata(int busno);

#ifdef CONFIG_PCI

#ifdef CONFIG_PCI_DOMAINS
static inline int pci_domain_nr(struct pci_bus *bus)
{
	struct pci_sysdata *sd = bus->sysdata;
	return sd->domain;
}

static inline int pci_proc_domain(struct pci_bus *bus)
{
	return pci_domain_nr(bus);
}
#endif

/* Can be used to override the logic in pci_scan_bus for skipping
   already-configured bus numbers - to be used for buggy BIOSes
   or architectures with incomplete PCI setup by the loader */

extern unsigned int pcibios_assign_all_busses(void);
extern int pci_legacy_init(void);
# ifdef CONFIG_ACPI
#  define x86_default_pci_init pci_acpi_init
# else
#  define x86_default_pci_init pci_legacy_init
# endif
#else
# define pcibios_assign_all_busses()	0
# define x86_default_pci_init		NULL
#endif

extern unsigned long pci_mem_start;
#define PCIBIOS_MIN_IO		0x1000
#define PCIBIOS_MIN_MEM		(pci_mem_start)

#define PCIBIOS_MIN_CARDBUS_IO	0x4000

extern int pcibios_enabled;
void pcibios_config_init(void);
struct pci_bus *pcibios_scan_root(int bus);

void pcibios_set_master(struct pci_dev *dev);
void pcibios_penalize_isa_irq(int irq, int active);
struct irq_routing_table *pcibios_get_irq_routing_table(void);
int pcibios_set_irq_routing(struct pci_dev *dev, int pin, int irq);


#define HAVE_PCI_MMAP
extern int pci_mmap_page_range(struct pci_dev *dev, struct vm_area_struct *vma,
			       enum pci_mmap_state mmap_state,
			       int write_combine);


#ifdef CONFIG_PCI
extern void early_quirks(void);
static inline void pci_dma_burst_advice(struct pci_dev *pdev __maybe_unused,
					enum pci_dma_burst_strategy *strat,
					unsigned long *strategy_parameter)
{
	*strat = PCI_DMA_BURST_INFINITY;
	*strategy_parameter = ~0UL;
}
#else
static inline void early_quirks(void) { }
#endif

extern void pci_iommu_alloc(void);

#ifdef CONFIG_PCI_MSI
/* implemented in arch/x86/kernel/apic/io_apic. */
struct msi_desc;
int native_setup_msi_irqs(struct pci_dev *dev, int nvec, int type);
void native_teardown_msi_irq(unsigned int irq);
#ifdef CONFIG_INTEL_PCI_MULTI_MSI
void native_teardown_msi_irqs(struct pci_dev *dev);
#endif
void native_restore_msi_irqs(struct pci_dev *dev, int irq);
int setup_msi_irq(struct pci_dev *dev, struct msi_desc *msidesc,
		  unsigned int irq_base, unsigned int irq_offset);
#else
#define native_setup_msi_irqs		NULL
#define native_teardown_msi_irq		NULL
#endif

#define PCI_DMA_BUS_IS_PHYS (dma_ops->is_phys)

#endif  /* __KERNEL__ */

#ifdef CONFIG_X86_64
#include <asm/pci_64.h>
#endif

/* implement the pci_ DMA API in terms of the generic device dma_ one */
#include <asm-generic/pci-dma-compat.h>

/* generic pci stuff */
#include <asm-generic/pci.h>
#define PCIBIOS_MAX_MEM_32 0xffffffff

#ifdef CONFIG_NUMA
/* Returns the node based on pci bus */
static inline int __pcibus_to_node(const struct pci_bus *bus)
{
	const struct pci_sysdata *sd = bus->sysdata;

	return sd->node;
}

static inline const struct cpumask *
cpumask_of_pcibus(const struct pci_bus *bus)
{
	int node;

	node = __pcibus_to_node(bus);
	return (node == -1) ? cpu_online_mask :
			      cpumask_of_node(node);
}
#endif

struct pci_setup_rom {
	struct setup_data data;
	uint16_t vendor;
	uint16_t devid;
	uint64_t pcilen;
	unsigned long segment;
	unsigned long bus;
	unsigned long device;
	unsigned long function;
	uint8_t romdata[0];
};

#define CE3100_SOC_DEVICE_ID 0x2E50
#define CE4100_SOC_DEVICE_ID 0x0708
#define CE4200_SOC_DEVICE_ID 0x0709
#define CE5300_SOC_DEVICE_ID 0x0C40
#define CE2600_SOC_DEVICE_ID 0x0931

#ifdef CONFIG_X86_PUMA6


#define INTELCE_EMMC_PCI_DEVICE_ID       0x070b
#define INTELCE_SFLASH_PCI_DEVICE_ID     0x08a0
#define INTELCE_HWMUTEX_PCI_DEVICE_ID    0x0949
#define INTELCE_GPIO_PCI_DEVICE_ID       0x2e67
#define INTELCE_CP_TOP_PCI_DEVICE_ID     0x2e52
#define INTELCE_DOCSIS_PCI_DEVICE_ID     0x0946
#define INTELCE_DOCSIS_DMA_PCI_DEVICE_ID     0x0948
#define INTELCE_L2_SWITCH_PCI_DEVICE_ID      0x0947



int intelce_get_soc_info(unsigned int *id, unsigned int *rev);

int intelce_set_board_type(unsigned int board_type);
int intelce_get_board_type(unsigned int *board_type);
int intelce_set_board_rev(unsigned int board_rev);
int intelce_get_board_rev(unsigned int *board_rev);
void intelce_set_flash_layout_table(u64 physical_addr, u32 len);
int intelce_get_flash_layout_table(unsigned char **table, int *len);

/** This enum defines the board types that can have CE2600
 * These values should be exactly same what defined in CEFDK */
typedef enum ce2600_board_type {
   HP_BOARD_TYPE = 0,
   HP_MG_BOARD_TYPE,
   FM_BOARD_TYPE,
   CAT_ISLAND_BOARD_TYPE,
   GS_BOARD_TYPE,
   CR_BOARD_TYPE,
   BL_BOARD_TYPE,
   AP_BOARD_TYPE,
   AP_MG_BOARD_TYPE,
   OP_MG_BOARD_TYPE
}ce2600_board_type_t;

/** This enum defines the intelce board revisions.
 * These values should be exactly same what defined in CEFDK */
typedef enum intelce_board_revision {
   BOARD_REVISION_0_0 = 0,
   BOARD_REVISION_0_1 = 1,
   BOARD_REVISION_0_2 = 2,
   BOARD_REVISION_1_0 = 10,
   BOARD_REVISION_1_1 = 11,
   BOARD_REVISION_1_2 = 12,
   BOARD_REVISION_2_0 = 20,
   BOARD_REVISION_2_1 = 21,
   BOARD_REVISION_2_2 = 22,
   BOARD_REVISION_3_0 = 30,
   BOARD_REVISION_3_1 = 31,
   BOARD_REVISION_3_2 = 32,
   BOARD_REVISION_4_0 = 40,
   BOARD_REVISION_4_1 = 41,
   BOARD_REVISION_4_2 = 42,
   BOARD_REVISION_5_0 = 50,
   BOARD_REVISION_5_1 = 51,
   BOARD_REVISION_5_2 = 52,

   BOARD_REVISION_UNKNOWN = 1000
}intelce_board_revision_t;

#endif

#endif /* _ASM_X86_PCI_H */
