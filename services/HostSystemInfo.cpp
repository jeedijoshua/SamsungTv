#include "HostSystemInfo.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QFile>
#include <QStorageInfo>
#include <QSysInfo>
#include <QThread>
#ifdef Q_OS_MACOS
#include <mach/mach.h>
#include <mach/mach_time.h>
#include <sys/sysctl.h>
#include <sys/time.h>
#elif defined(Q_OS_LINUX)
#include <sys/sysinfo.h>
#include <unistd.h>
#endif

HostSystemInfo::HostSystemInfo(QObject *parent) : QObject(parent) { refresh(); }

QString HostSystemInfo::hostKind() const {
#ifdef Q_OS_MACOS
    return QStringLiteral("macOS development host");
#elif defined(Q_OS_LINUX)
    return QStringLiteral("Linux host · target hardware unverified");
#else
    return QStringLiteral("Unsupported development host");
#endif
}

QString HostSystemInfo::applicationVersion() const { return QCoreApplication::applicationVersion(); }

void HostSystemInfo::refresh() {
    m_os = QSysInfo::prettyProductName();
    m_arch = QSysInfo::currentCpuArchitecture();
    m_cores = QThread::idealThreadCount();
    m_cpuModel = QStringLiteral("Unavailable");
    m_totalRam = m_availableRam = m_processMemory = m_uptimeSeconds = -1;
#ifdef Q_OS_MACOS
    char model[256]{}; size_t modelSize = sizeof(model);
    if (sysctlbyname("machdep.cpu.brand_string", model, &modelSize, nullptr, 0) != 0) {
        modelSize = sizeof(model);
        if (sysctlbyname("hw.model", model, &modelSize, nullptr, 0) != 0) model[0] = '\0';
    }
    if (model[0]) m_cpuModel = QString::fromUtf8(model);
    uint64_t bytes = 0; size_t size = sizeof(bytes);
    if (sysctlbyname("hw.memsize", &bytes, &size, nullptr, 0) == 0) m_totalRam = qint64(bytes);
    mach_port_t host = mach_host_self();
    vm_statistics64_data_t stats{}; mach_msg_type_number_t count = HOST_VM_INFO64_COUNT;
    if (host_statistics64(host, HOST_VM_INFO64, reinterpret_cast<host_info64_t>(&stats), &count) == KERN_SUCCESS) {
        vm_size_t pageSize = 0;
        if (host_page_size(host, &pageSize) == KERN_SUCCESS)
            m_availableRam = qint64(stats.free_count + stats.inactive_count) * qint64(pageSize);
    }
    mach_port_deallocate(mach_task_self(), host);
    mach_task_basic_info_data_t task{}; count = MACH_TASK_BASIC_INFO_COUNT;
    if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, reinterpret_cast<task_info_t>(&task), &count) == KERN_SUCCESS)
        m_processMemory = qint64(task.resident_size);
    timeval boot{}; size = sizeof(boot);
    if (sysctlbyname("kern.boottime", &boot, &size, nullptr, 0) == 0)
        m_uptimeSeconds = qMax<qint64>(0, qint64(QDateTime::currentSecsSinceEpoch()) - qint64(boot.tv_sec));
    else {
        mach_timebase_info_data_t scale{};
        if (mach_timebase_info(&scale) == KERN_SUCCESS && scale.denom != 0)
            m_uptimeSeconds = qint64((static_cast<long double>(mach_continuous_time()) * scale.numer / scale.denom) / 1000000000.0L);
    }
#elif defined(Q_OS_LINUX)
    QFile cpu(QStringLiteral("/proc/cpuinfo"));
    if (cpu.open(QIODevice::ReadOnly)) {
        const auto lines = cpu.read(16384).split('\n');
        for (const auto &line : lines) {
            const int colon = line.indexOf(':');
            if (colon < 0) continue;
            const QByteArray key = line.left(colon).trimmed().toLower();
            if (key == "model name" || key == "hardware" || key == "processor") {
                const auto value = line.mid(colon + 1).trimmed();
                if (!value.isEmpty() && (key != "processor" || !value.at(0).isDigit())) {
                    m_cpuModel = QString::fromUtf8(value); break;
                }
            }
        }
    }
    sysinfo info{};
    if (::sysinfo(&info) == 0) {
        m_totalRam = qint64(info.totalram) * qint64(info.mem_unit);
        m_availableRam = qint64(info.freeram + info.bufferram) * qint64(info.mem_unit);
        m_uptimeSeconds = info.uptime;
    }
    QFile statm(QStringLiteral("/proc/self/statm"));
    if (statm.open(QIODevice::ReadOnly)) {
        const auto fields = statm.read(128).simplified().split(' ');
        if (fields.size() > 1) {
            bool ok = false; const qint64 pages = fields.at(1).toLongLong(&ok);
            if (ok) m_processMemory = pages * qint64(::sysconf(_SC_PAGESIZE));
        }
    }
#endif
    const QStorageInfo root = QStorageInfo::root();
    m_storageCapacity = root.isValid() && root.isReady() ? root.bytesTotal() : -1;
    m_storageAvailable = root.isValid() && root.isReady() ? root.bytesAvailable() : -1;
    emit changed();
}
