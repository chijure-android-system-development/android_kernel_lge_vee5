#ifndef __MTK_DEBUG_H__
#define __MTK_DEBUG_H__

#include "img_types.h"

#ifdef MTK_DEBUG

#if defined (__cplusplus)
extern "C" {
#endif

IMG_IMPORT IMG_VOID IMG_CALLCONV MTKDebugInit(IMG_VOID);
IMG_IMPORT IMG_VOID IMG_CALLCONV MTKDebugSetInfo(const IMG_CHAR* acDebugMsg, IMG_INT32 i32Size);
IMG_IMPORT IMG_VOID IMG_CALLCONV MTKDebugGetInfo(IMG_CHAR* acDebugMsg, IMG_INT32 i32Size);
IMG_IMPORT IMG_VOID IMG_CALLCONV MTKDebugEnable3DMemInfo(IMG_BOOL bEnable);
IMG_IMPORT IMG_BOOL IMG_CALLCONV MTKDebugIsEnable3DMemInfo(IMG_VOID);

#if defined (__cplusplus)
}
#endif

#endif

#endif	/* __MTK_DEBUG_H__ */

/******************************************************************************
 End of file (mtk_debug.h)
******************************************************************************/

