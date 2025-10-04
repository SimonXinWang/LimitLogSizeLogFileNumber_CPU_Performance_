#ifndef APPTHREADCPUUSAGE_H
#define APPTHREADCPUUSAGE_H

#include <QObject>

//
//TODO, to add CPU usage measurement for current process
//
class AppThreadCpuUsage : public QObject
{
    Q_OBJECT
public:
    explicit AppThreadCpuUsage(QObject *parent = nullptr);

signals:
};

#endif // APPTHREADCPUUSAGE_H
