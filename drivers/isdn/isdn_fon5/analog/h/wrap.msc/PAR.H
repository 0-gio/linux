/*=====================================================================*\
\*=====================================================================*/
#ifndef PAR_H
#define PAR_H
#ifdef __cplusplus
extern "C" {
#endif

void	*CA_MALLOC	( unsigned a);
void	*CA_FREE	( void *a);

#define par_malloc(a)	CA_MALLOC(a)
#define par_free(a)	CA_FREE(a)
#ifdef __cplusplus
}
#endif
#endif
