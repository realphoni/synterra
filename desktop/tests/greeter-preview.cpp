#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlPropertyMap>
#include <QAbstractListModel>
#include <QQuickWindow>
#include <QQuickItem>
#include <QImage>
#include <QTimer>
#include <QTemporaryDir>
#include <QFile>
#include <QSettings>
#include <functional>
#include <QtTest/QTest>
#include <iostream>

class Sessions final : public QAbstractListModel {
    Q_OBJECT
    Q_PROPERTY(int lastIndex READ lastIndex CONSTANT)
public:
    int lastIndex() const { return 0; }
    int rowCount(const QModelIndex &parent = {}) const override { return parent.isValid() ? 0 : 1; }
    QVariant data(const QModelIndex &index, int role) const override { return index.isValid() && role == Qt::UserRole ? QVariant("Plasma (Wayland)") : QVariant(); }
    QHash<int, QByteArray> roleNames() const override { return {{Qt::UserRole, "name"}}; }
};
class Greeter final : public QObject {
    Q_OBJECT
public:
    bool requested = false;
    int requests = 0;
    Q_INVOKABLE void login(const QString &user, const QString &password, int session) { ++requests; requested = user == "fixture" && password == "fixture-only" && session == 0; emit loginFailed(); }
signals:
    void loginFailed();
    void loginSucceeded();
};
int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    const bool introTests = app.arguments().contains("--intro-tests");
    if (introTests) {
        if (app.arguments().size() != 6) return 2;
        QTemporaryDir state; if (!state.isValid()) return 1;
        QString themePath = app.arguments().at(1);
        const auto movie = QUrl::fromLocalFile(app.arguments().at(4)).toString();
        const auto stateFile = state.filePath("intro.ini");
        auto waitFor = [](const std::function<bool()> &condition, int timeout=8000) {
            for(int elapsed=0;elapsed<timeout;elapsed+=20) { if(condition())return true;QTest::qWait(20); }
            return condition();
        };
        auto exercise = [&](bool enabled, const QString &source, bool shouldPlay, bool skip, bool fail, const QString &capture) {
            QQmlPropertyMap user, config;
            user.insert("lastUser", "fixture"); config.insert("background", app.arguments().at(2)); config.insert("logo", app.arguments().at(3));
            config.insert("introEnabled", enabled ? "true" : "false"); config.insert("introMovie", source);
            config.insert("introStateLocation", QUrl::fromLocalFile(stateFile).toString());
            Sessions sessions; Greeter greeter; QQmlApplicationEngine engine;
            engine.rootContext()->setContextProperty("userModel", &user); engine.rootContext()->setContextProperty("config", &config);
            engine.rootContext()->setContextProperty("sessionModel", &sessions); engine.rootContext()->setContextProperty("sddm", &greeter);
            engine.load(QUrl::fromLocalFile(themePath)); if(engine.rootObjects().isEmpty())return false;
            auto root=engine.rootObjects().first(); auto item=qobject_cast<QQuickItem*>(root); if(!item)return false;
            QQuickWindow window; item->setParentItem(window.contentItem()); window.resize(1280,800);window.show();
            auto panel=root->findChild<QObject*>("loginPanel"); if(!panel)return false;
            if(root->property("introActive").toBool()!=shouldPlay) return false;
            if(shouldPlay) {
                if(panel->property("visible").toBool())return false;
                QMetaObject::invokeMethod(root,"submit");if(greeter.requests!=0)return false;
                if(fail) {
                    if(!waitFor([&]{return !root->property("introActive").toBool();}))return false;
                    if(QSettings(stateFile,QSettings::IniFormat).value("Amethyst3015/completed",false).toBool())return false;
                } else if(skip) {
                    // Wait for real video decoding in the greeter, then exercise its keyboard skip.
                    if(!waitFor([&]{auto media=root->findChild<QObject*>("introMedia");return media && media->property("position").toLongLong()>3200;}))return false;
                    if(!window.grabWindow().save(capture))return false;
                    QTest::keyClick(&window,Qt::Key_Escape);
                    if(!waitFor([&]{return !root->property("introActive").toBool();}))return false;
                } else {
                    if(!waitFor([&]{return !root->property("introActive").toBool();}))return false;
                }
            }
            if(!panel->property("visible").toBool())return false;
            auto password=root->findChild<QObject*>("password");if(!password)return false;
            password->setProperty("text","fixture-only");QMetaObject::invokeMethod(root,"submit");
            return greeter.requested && password->property("text").toString().isEmpty();
        };
        if(!exercise(false,movie,false,false,false,{})) {std::cerr<<"Live-disabled test failed\n";return 1;}
        if(!exercise(true,movie,true,true,false,qEnvironmentVariable("SYNTERRA_GREETER_SCREENSHOT"))) {std::cerr<<"Playback/skip test failed\n";return 1;}
        if(!QSettings(stateFile,QSettings::IniFormat).value("Amethyst3015/completed",false).toBool())return 1;
        if(!exercise(true,movie,false,false,false,{})) {std::cerr<<"Remembered state test failed\n";return 1;}
        QSettings reset(stateFile,QSettings::IniFormat);reset.clear();reset.sync();
        if(!exercise(true,QUrl::fromLocalFile(state.filePath("missing.mp4")).toString(),true,false,true,{})) {std::cerr<<"Missing media fallback failed\n";return 1;}
        const auto originalTheme = themePath; themePath = state.filePath("Main.qml");
        if(!QFile::copy(originalTheme,themePath))return 1;
        if(!exercise(true,movie,true,false,true,{})) {std::cerr<<"Missing component fallback failed\n";return 1;}
        themePath = originalTheme;
        if(!exercise(true,movie,true,false,false,{})) {std::cerr<<"Natural completion test failed\n";return 1;}
        if(!QSettings(stateFile,QSettings::IniFormat).value("Amethyst3015/completed",false).toBool())return 1;
        std::cout<<"PASS: pre-login video renders; live suppression, auth gating, Escape skip, persistent completion, replay suppression, missing-media/component fallback and natural completion.\n";
        return 0;
    }
    if (app.arguments().size() != 4) return 2;
    QQmlPropertyMap user, config; user.insert("lastUser", "fixture"); config.insert("background", app.arguments().at(2)); config.insert("logo", app.arguments().at(3)); Sessions sessions; Greeter greeter;
    QQmlApplicationEngine engine; engine.rootContext()->setContextProperty("userModel", &user); engine.rootContext()->setContextProperty("config", &config); engine.rootContext()->setContextProperty("sessionModel", &sessions); engine.rootContext()->setContextProperty("sddm", &greeter);
    engine.load(QUrl::fromLocalFile(app.arguments().at(1)));
    if (engine.rootObjects().isEmpty()) return 1;
    auto root = engine.rootObjects().first(); auto window = new QQuickWindow; root->setParent(window);
    auto item = qobject_cast<QQuickItem *>(root); if (!item) return 1;
    item->setParentItem(window->contentItem()); window->resize(1280, 800); window->show();
    QTimer::singleShot(500, &app, [&] {
        auto password = root->findChild<QObject *>("password"); auto login = root->findChild<QObject *>("loginButton");
        if (!password || !login || password->property("echoMode").toInt() != 2) { app.exit(1); return; }
        password->setProperty("text", "fixture-only"); QMetaObject::invokeMethod(login, "clicked");
        if (!greeter.requested || !password->property("text").toString().isEmpty()) { app.exit(1); return; }
        auto error = root->findChild<QObject *>("errorMessage"); if (!error || error->property("text").toString().isEmpty()) { app.exit(1); return; }
        error->setProperty("text", "");
        if (!window->grabWindow().save(qEnvironmentVariable("SYNTERRA_GREETER_SCREENSHOT"))) { app.exit(1); return; }
        std::cout << "PASS: actual login QML renders, session roles resolve, password is masked and failed authentication clears its field.\n"; app.quit();
    });
    QTimer::singleShot(5000, &app, [&] { app.exit(1); });
    const int status = app.exec(); delete window; return status;
}
#include "greeter-preview.moc"
