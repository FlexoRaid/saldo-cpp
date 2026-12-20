#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QMainWindow>
#include <QObject>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUrl>
#include <QWebChannel>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include <QWebEngineView>

class SaldoStorage : public QObject {
    Q_OBJECT
public:
    explicit SaldoStorage(QObject* parent = nullptr) : QObject(parent) {
        QString dirPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dirPath);
        filePath = dirPath + "/saldo.json";
    }

    Q_INVOKABLE QString loadData() const {
        QFile file(filePath);
        if (!file.exists()) {
            return QStringLiteral("{}");
        }
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return QStringLiteral("{}");
        }
        QByteArray raw = file.readAll();
        QJsonParseError err{};
        QJsonDocument doc = QJsonDocument::fromJson(raw, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            return QStringLiteral("{}");
        }
        return QString::fromUtf8(doc.toJson(QJsonDocument::Compact));
    }

    Q_INVOKABLE bool saveData(const QString& jsonText) const {
        QJsonParseError err{};
        QJsonDocument doc = QJsonDocument::fromJson(jsonText.toUtf8(), &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            return false;
        }
        QSaveFile file(filePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            return false;
        }
        file.write(doc.toJson(QJsonDocument::Indented));
        return file.commit();
    }

    Q_INVOKABLE QString storagePath() const {
        return filePath;
    }

private:
    QString filePath;
};

int main(int argc, char* argv[]) {
    QCoreApplication::setOrganizationName(QStringLiteral("saldo"));
    QCoreApplication::setApplicationName(QStringLiteral("saldo"));

    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Saldo – Finanzen"));
    window.resize(1280, 820);

    auto* view = new QWebEngineView(&window);
    auto* channel = new QWebChannel(view->page());
    auto* storage = new SaldoStorage(&window);

    channel->registerObject(QStringLiteral("saldoStorage"), storage);
    view->page()->setWebChannel(channel);
    view->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);

    view->setUrl(QUrl(QStringLiteral("qrc:/resources/saldo.html")));
    window.setCentralWidget(view);
    window.show();

    return app.exec();
}

#include "main.moc"