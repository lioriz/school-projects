#ifndef __PRINTERCONTROLER_H__
#define __PRINTERCONTROLER_H__

#define DEFULT_FILE_NAME "Printer.c"
#define MESSAGE "Message number"

typedef struct
{
    int m_verbose;
    int m_create;
    int m_delete;
    int m_nOfMessage;
    int m_simulation;
    int m_pause;
    int m_run;
    char* m_fileName;
}Info;


#endif /*__PRINTERCONTROLER_H__*/