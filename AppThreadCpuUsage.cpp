#include "AppThreadCpuUsage.h"
#include <QObject>
#include <QTimer>
#include <QFile>
#include <QDebug>
#include <QStringList>
#include <chrono>

//
//TODO, to add CPU usage measurement for current process
//
AppThreadCpuUsage::AppThreadCpuUsage(QObject *parent)
    : QObject{parent}
{




}

class CpuMonitor : public QObject
{
    Q_OBJECT

public:
    explicit CpuMonitor(QObject *parent = nullptr) : QObject(parent)
    {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &CpuMonitor::updateCpuUsage);
        timer->start(1000); // Update every 1 second

        // Initial read for baseline
        readCpuStats(prevIdle, prevTotal);
        startTime = std::chrono::steady_clock::now(); // Start time point
    }

signals:
    void cpuUsageUpdated(double usage); // Emit the CPU percentage

private slots:
    void updateCpuUsage()
    {
        unsigned long long idle, total;
        readCpuStats(idle, total);

        // Calculate deltas
        unsigned long long deltaIdle = idle - prevIdle;
        unsigned long long deltaTotal = total - prevTotal;

        // Elapsed time since last update (in milliseconds)
        auto endTime = std::chrono::steady_clock::now();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
        startTime = endTime;

        // Approximate CPU usage: (total active time) / (total time) * 100
        double cpuUsage = (deltaTotal > 0) ? (100.0 * (deltaTotal - deltaIdle) / deltaTotal) : 0.0;

        prevIdle = idle;
        prevTotal = total;

        emit cpuUsageUpdated(cpuUsage);
        qDebug() << "CPU Usage:" << cpuUsage << "% (Elapsed:" << elapsedMs << "ms)";
    }

private:
    void readCpuStats(unsigned long long &idle, unsigned long long &total)
    {
        QFile file("/proc/stat");
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Failed to open /proc/stat";
            idle = 0;
            total = 0;
            return;
        }

        QString line = file.readLine();
        file.close();

        QStringList parts = line.split(QRegExp("\\s+"), Qt::SkipEmptyParts);

        if (parts.size() < 5 || parts[0] != "cpu") {
            qDebug() << "Invalid /proc/stat format";
            idle = 0;
            total = 0;
            return;
        }

        unsigned long long user = parts[1].toULongLong();
        unsigned long long nice = parts[2].toULongLong();
        unsigned long long system = parts[3].toULongLong();
        unsigned long long idleTime = parts[4].toULongLong();
        unsigned long long iowait = (parts.size() > 5) ? parts[5].toULongLong() : 0;
        unsigned long long irq = (parts.size() > 6) ? parts[6].toULongLong() : 0;
        unsigned long long softirq = (parts.size() > 7) ? parts[7].toULongLong() : 0;
        unsigned long long steal = (parts.size() > 8) ? parts[8].toULongLong() : 0;

        idle = idleTime + iowait;
        total = user + nice + system + idle + irq + softirq + steal;
    }

    QTimer *timer;
    std::chrono::steady_clock::time_point startTime;
    unsigned long long prevIdle = 0;
    unsigned long long prevTotal = 0;
};
