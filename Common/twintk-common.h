#ifndef _TWINTK_COMMON_H_
#define _TWINTK_COMMON_H_

#ifdef  __cplusplus
extern "C" {
#endif

#ifndef TW_MIN
#define TW_MIN(a,b)    ((a) < (b) ? (a) : (b))
#endif

#ifndef TW_MAX
#define TW_MAX(a,b)    ((a) > (b) ? (a) : (b))
#endif

#ifndef TW_ABS
#define TW_ABS(a)      ((a) > 0 ? (a) : -(a))
#endif

#ifndef TW_CEIL
#define TW_CEIL(x) (int)((x)+1.0)
#endif

#ifndef TW_MALLOC
#define TW_MALLOC(nelem,type)   (type *)malloc(nelem*sizeof(type))
#endif

#ifndef TW_REALLOC
#define TW_REALLOC(ptr,nelem,type) ((type *)realloc((ptr),(nelem)*sizeof(type)))
#endif

#ifndef TW_FALSE
#define TW_FALSE 0
#endif

#ifndef TW_TRUE
#define TW_TRUE -1              /* All bits 1 */
#endif

typedef int boolean;

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef __H_
