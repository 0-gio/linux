/* Modifications were made by Linksys on or before Tue Jun 28 02:09:43 PDT 2016 */
int sg_copy(struct scatterlist *sg_from, struct scatterlist *sg_to, int len);
struct scatterlist *sg_advance(struct scatterlist *sg, int consumed);
