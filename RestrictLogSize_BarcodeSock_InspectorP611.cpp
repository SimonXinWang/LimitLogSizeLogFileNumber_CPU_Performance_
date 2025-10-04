
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <qdir.h>
#include <qdatetime.h>
#include "RestrictLogSize_BarcodeSock_InspectorP611.h"


// Barcode scanner with InpectorP611 Vision camera
BarcodeSock_InspectorP611::BarcodeSock_InspectorP611(unsigned int Port, char * IPAddress, Barcode_Connection * barcode_Connect)
    : BarcodeSock(Port, IPAddress, barcode_Connect)
{    
    return;
}


/* See header for description*/
// comment coding style used during TNA source code era
int BarcodeSock_InspectorP611::OpenNewInspectorP611SuperDebug()
{
    QString NewSD_Filename;
    QString name;
    QString fopenname;
    if(inspectorp611_lib_super_debug_file_ != NULL)
    {
#ifndef DEBUG_RUN_TIME_DOUBLE_FREE_REMOVE_FILE_FREE
        // There was an run time Seg fault error when memeory is double freed
        // 
        // This unlikely caused the run time error for double free calling
        // add this back later
        fclose(inspectorp611_lib_super_debug_file_);
        inspectorp611_lib_super_debug_file_ = NULL;
#endif
    }

    name = "InspectorP611BarCodeDebug";
    QString tmpstr, timeStamp;
    tmpstr = name + "*";
    //
    // QDir initialisation
    // one syntax to intialise class object
    // 3. Direct Initialization
    //Pass constructor arguments in parentheses:
    //MyClass c(10);        i.e. calls MyClass(int)

    //QDir::QDir(const QString &path, const QString &nameFilter, QDir::SortFlags sort = SortFlags(Name | IgnoreCase), QDir::Filters filters = AllEntries)
    // Constructs a QDir with path path, that filters its entries by name using nameFilter and by attributes using filters. 
    //It also sorts the names using sort.
    QDir DeleteDir("../log/", tmpstr);
    while( DeleteDir.count() >= 10 )		//Limit max number of logs of this type
    {
        DeleteDir.remove( DeleteDir[0] );
        DeleteDir.refresh();
    }

    QDir DeleteDirTotal("../log/","*.tab",QDir::Time | QDir::Reversed);
    while( DeleteDirTotal.count() >= 50 )				//Limit max number of logs of any type. This will be about 100Mb on disk
    {
        DeleteDirTotal.remove( DeleteDirTotal[0] );
        DeleteDirTotal.refresh();
    }

    timeStamp = QDateTime::currentDateTime().toString( "yyyy-MM-dd-Thh-mm-ss"/*Qt::ISODate*/ );
    // print to  QString tmpstr with a path containing current datetime
    tmpstr.sprintf("../log/%s_%s.csv",
                   name.latin1(),timeStamp.latin1());
    fopenname.sprintf("%s",tmpstr.latin1());

    // open and return FILE pointer for content processing
    inspectorp611_lib_super_debug_file_  = fopen(fopenname.latin1(),"a+");
    if(inspectorp611_lib_super_debug_file_ == NULL)
    {	return 1;
    }

    //the C standard library function ftell (declared in <stdio.h>) is used to get the current position of the file pointer in a stream.
    // It returns the current value of the file position indicator for the given stream.
    if(ftell(inspectorp611_lib_super_debug_file_) == 0)	//New File
    {	
        // if flag is set in TNAConfig.xml, create a new SuperDebugFile 
        if(super_debug_mode_ == 1)
        {
            fprintf(inspectorp611_lib_super_debug_file_,
                "Barcode,"
                "mmSinceLast,"
                "FilmV,"
                "TimeSinceLast_mS,"
                "BCCount,"
                "BarcodeCountCountedByNumberOfInspectroP611LibRecognisedBarcode\n");
        }
    }
    return 0;
}

/* See header for description*/
int BarcodeSock_InspectorP611::SaveSuperDebugLogInstantly()
{
#ifndef DEBUG_RUN_TIME_DOUBLE_FREE_REMOVE_FILE_FREE
    // This likely caused the run time error for double free calling
    // remove this line after monitoring further if there is still crashing
    fclose(inspectorp611_lib_super_debug_file_);
#endif
    if(inspectorp611_lib_super_debug_file_ == NULL)
    {
        return 1;
    }
    // restrict size of SuperDebugFile
    if(ftell(inspectorp611_lib_super_debug_file_) > (1 * 1024))	//New File Every 1KB
    //	if(ftell(inspectorp611_lib_super_debug_file_) > (1024 * 2))	//New File  Testing
    {
        fclose(inspectorp611_lib_super_debug_file_);
        inspectorp611_lib_super_debug_file_ = NULL;
        OpenNewInspectorP611SuperDebug();
    }
    return 0;
}


//
//TODO, to add CPU usage measurement for current process
//
#include <sys/resource.h>
#include <chrono>
#include <iostream>
#include <unistd.h>

void measureCpuForSegment() {
    struct rusage startUsage, endUsage;
    auto startTime = std::chrono::steady_clock::now(); // Monotonic clock for wall time

    if (getrusage(RUSAGE_SELF, &startUsage) != 0) {
        std::cerr << "Failed to get initial rusage\n";
        return;
    }

    // Your specific code segment
    volatile double sum = 0.0;
    for (int i = 0; i < 100000000; ++i) {
        sum += i * 0.01;
    }

    if (getrusage(RUSAGE_SELF, &endUsage) != 0) {
        std::cerr << "Failed to get final rusage\n";
        return;
    }
    auto endTime = std::chrono::steady_clock::now();
    double elapsedSeconds = std::chrono::duration<double>(endTime - startTime).count();

    double startUser = startUsage.ru_utime.tv_sec + startUsage.ru_utime.tv_usec / 1000000.0;
    double startSys = startUsage.ru_stime.tv_sec + startUsage.ru_stime.tv_usec / 1000000.0;
    double endUser = endUsage.ru_utime.tv_sec + endUsage.ru_utime.tv_usec / 1000000.0;
    double endSys = endUsage.ru_stime.tv_sec + endUsage.ru_stime.tv_usec / 1000000.0;

    double deltaCpu = (endUser - startUser) + (endSys - startSys);

    double cpuPercent = (elapsedSeconds > 0) ? (deltaCpu / elapsedSeconds) * 100.0 : 0.0;

    int numCores = sysconf(_SC_NPROCESSORS_ONLN);
    double scaledCpuPercent = cpuPercent * numCores;

    std::cout << "CPU Usage for segment: " << cpuPercent << "% (Scaled: " << scaledCpuPercent << "%)\n";
    std::cout << "Elapsed wall-clock time: " << elapsedSeconds << " seconds\n";
}