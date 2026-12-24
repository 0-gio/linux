#ifndef _PTM_MII_SW_WANIF_
#define _PTM_MII_SW_WANIF_

#define USE_PTM_MII_WANIF	1
#ifdef USE_PTM_MII_WANIF
extern int ptm_mii_register_wanif(char *name, unsigned char *addr, int svid, int cvid, int isbridge);
extern int ptm_mii_unregister_wanif(char *name);
extern int ptm_mii_update_wanif_macaddr(char *name, unsigned char *addr);
extern int ptm_mii_update_qmap(char *name, unsigned char path, unsigned char *qid);
#endif /*USE_PTM_MII_WANIF*/
#endif /*_PTM_MII_SW_WANIF_*/

