#ifndef _TWINTK_COMMON_H_
#define _TWINTK_COMMON_H_

#ifdef  __cplusplus
extern "C" {
#endif

#define TW_MIN(a,b)    ((a) < (b) ? (a) : (b))
#define TW_MAX(a,b)    ((a) > (b) ? (a) : (b))
#define TW_ABS(a)      ((a) > 0 ? (a) : -(a))
#define TW_CEIL(x) (int)((x)+1.0)

#define TW_MALLOC(nelem,type)   (type *)malloc(nelem*sizeof(type))
#define TW_REALLOC(ptr,nelem,type) ((type *)realloc((ptr),(nelem)*sizeof(type)))

#define TW_FALSE 0
#define TW_TRUE -1              /* All bits 1 */

#define TW_SUCCESS 0
#define TW_FAILURE -1

typedef int boolean;

#ifdef  __cplusplus
}
#endif

#endif  // #ifndef __H_
