#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QObject>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QMutexLocker>
#include <QStandardPaths>
#include <QTextStream>
#include <QVariantList>
#include <QVariantMap>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <cstdio>
#include <cstdlib>

// ЛР4: запись и чтение логов в файл

class LogBridge : public QObject
{
    Q_OBJECT
public:
    explicit LogBridge(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE void writeLog(const QString &line) {
        QFile file(QDir::homePath() + "/sensor.log");
        if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&file);
            out << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss ")
                << line << "\n";
            file.close();
        }
    }

    Q_INVOKABLE QString readLog() {
        QFile file(QDir::homePath() + "/sensor.log");
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            return QString();
        QTextStream in(&file);
        QString content = in.readAll();
        file.close();
        return content;
    }
};

class DbLogger : public QObject
{
    Q_OBJECT
public:
    explicit DbLogger(QObject *parent = nullptr) : QObject(parent) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName(QDir::homePath() + "/sensor.db");
        if (!db.open()) {
            qDebug() << "DB open error:" << db.lastError().text();
            return;
        }
        QSqlQuery q;
        q.exec("CREATE TABLE IF NOT EXISTS measurements ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
               "timestamp TEXT NOT NULL, "
               "temperature REAL NOT NULL)");
    }

    Q_INVOKABLE void saveMeasurement(double temp) {
        QSqlQuery q;
        q.prepare("INSERT INTO measurements (timestamp, temperature) VALUES (?, ?)");
        q.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        q.addBindValue(temp);
        if (!q.exec())
            qDebug() << "Insert error:" << q.lastError().text();
        // Автоочистка: оставляем только 10 последних записей
        QSqlQuery c;
        c.exec("DELETE FROM measurements WHERE id NOT IN "
               "(SELECT id FROM measurements ORDER BY id DESC LIMIT 10)");
    }

    Q_INVOKABLE QVariantList getHistory(int limit = 50) {
        QVariantList result;
        QSqlQuery q;
        q.prepare("SELECT timestamp, temperature FROM measurements ORDER BY id DESC LIMIT ?");
        q.addBindValue(limit);
        if (q.exec()) {
            while (q.next()) {
                QVariantMap row;
                row["time"] = q.value(0).toString();
                row["temp"] = q.value(1).toDouble();
                result.append(row);
            }
        }
        return result;
    }

private:
    QSqlDatabase db;
};


// Обработчик qDebug() — пишет в app.log

static QString g_logFilePath;
static QMutex g_logMutex;

static void fileLogger(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context)
    const char *level = "DEBUG";
    switch (type) {
    case QtDebugMsg:    level = "DEBUG"; break;
    case QtInfoMsg:     level = "INFO";  break;
    case QtWarningMsg:  level = "WARN";  break;
    case QtCriticalMsg: level = "ERROR"; break;
    case QtFatalMsg:    level = "FATAL"; break;
    }

    const QString line = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
                         + " [" + QString::fromLatin1(level) + "] " + msg;

    std::fprintf(stderr, "%s\n", line.toUtf8().constData());

    QMutexLocker locker(&g_logMutex);
    if (!g_logFilePath.isEmpty()) {
        QFile file(g_logFilePath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            QTextStream out(&file);
            out.setCodec("UTF-8");
            out << line << "\n";
        }
    }

    if (type == QtFatalMsg)
        std::abort();
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    app.setOrganizationName(QStringLiteral("ru.template"));
    app.setApplicationName(QStringLiteral("SensorMonitor"));

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    g_logFilePath = dataDir + QStringLiteral("/app.log");

    qInstallMessageHandler(fileLogger);
    qDebug().noquote() << "Приложение запущено. Каталог данных:" << dataDir;

    QQmlApplicationEngine engine;

    LogBridge logBridge;
    DbLogger dbLogger;

    engine.rootContext()->setContextProperty("logBridge", &logBridge);
    engine.rootContext()->setContextProperty("dbLogger", &dbLogger);

    const QUrl url(QStringLiteral("file:///usr/share/ru.template.SensorMonitor/qml/SensorMonitor.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}

#include "main.moc"
