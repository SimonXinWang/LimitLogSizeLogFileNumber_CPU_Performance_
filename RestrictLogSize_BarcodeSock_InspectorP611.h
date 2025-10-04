/**************************************************************
*  File: Barcode_Connection_Vision_InspectorP611.h
*
*  The purpose of this class file is to learn 
*  how to restrict multiple number of file saved on local dir
*
*
* Author: Simon Wang
* Date: 2025
**************************************************************/

#ifndef BARCODESOCK_INSPECTORP611_H
#define BARCODESOCK_INSPECTORP611_H




#include <stdlib.h>
#include <qtimer.h>


class BarcodeSock_InspectorP611: public BarcodeSock
{
    Q_OBJECT
public:    

    // flag to indicate if there is already a debug file    
    // FILE pt to points at existing debug file    
    FILE * inspectorp611_lib_super_debug_file_;

    BarcodeSock_InspectorP611(unsigned int Port, char * IPAddress, Barcode_Connection * barcode_Connect);

    ~BarcodeSock_InspectorP611();

    //@Brief: Open the debug file to prepare for writing InspectorP611 lib' recognised
    // barcode
    int OpenNewInspectorP611SuperDebug();

    //@Brief: Close exiting debug log, and create a new one when reaching a log file size
    int SaveSuperDebugLogInstantly();

}