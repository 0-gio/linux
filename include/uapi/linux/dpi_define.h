
#ifndef _DPI_DEFINE_H_
#define _DPI_DEFINE_H_

struct APP_MARK {
    int classified_done:1,
        blocked:1,
        qos_mark:6,
        classified_categ_id:8,
        classified_app_id:16;
};

#define APP_DPI_MAX_PKTNUM      (25)

typedef struct APP_MARK APPMARK;

#endif
