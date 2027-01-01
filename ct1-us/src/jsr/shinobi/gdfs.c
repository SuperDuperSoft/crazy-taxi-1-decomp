/* @unit 0C14ADBC-0C14C0EC +r13 +jsrsizeflags +bsym=0C2B61DC +csym=0C172B90 +dsym=0C17580C +abs=_gdDecSubcode=0C15D2B8,_gdFsClose=0C15DD8C,_gdFsCreateDirhn=0C15DD68,_gdFsGetDirEnt=0C15D8EE,_gdFsGetGdDcf=0C15D718,_gdFsInitOvl=0C14C130,_gdFsMemcpy=0C15D74C,_gdFsRead=0C15DEB6,_gdFsReopenHn=0C15DD1A,_gdFsSearchName=0C15D9BE,_gdFsSearchPath=0C15DA2E,_gdFsSearchPath_dds=0C15DB2E,_gdFsWaitCompleteReq=0C15DC88,_gdGdcG1DmaEnd=0C16544C,_syChainAddHandler=0C15E5BC,_syChainDeleteHandler=0C15E8C4 +inc=sdk_jsr/sdk/sofdec +inc=sdk_jsr/sdk/shinobi +inc=sdk_jsr/sdk +inc=sdk_jsr/sdk/include */
/* reshaped Jet Set Radio, see sdk_jsr/ORIGIN.md. GDFS_108 is their switch for the older library: gdFsReinitG does not clear istray. */
#define GDFS_108
#include "shinobi/gdfs.c"
