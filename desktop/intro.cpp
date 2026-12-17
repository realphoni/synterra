#include "intro-state.h"
#include <QApplication>
#include <QAudioOutput>
#include <QAudioBufferOutput>
#include <QAudioBuffer>
#include <QFileInfo>
#include <QKeyEvent>
#include <QLabel>
#include <QLockFile>
#include <QMediaPlayer>
#include <QPushButton>
#include <QStandardPaths>
#include <QTimer>
#include <QUrl>
#include <QVideoFrame>
#include <QVideoSink>
#include <QVideoWidget>
#include <unistd.h>
#include <memory>

class IntroWindow : public QWidget {
    QMediaPlayer player;
    QAudioOutput audio;
    QAudioBufferOutput decodedAudio;
    QVideoWidget *video;
    QPushButton *skip;
    QLabel *hint;
    QTimer startup,watchdog,diagnostics;
    QString stateDirectory,testDirectory;
    bool automatic,test,finished=false,captured=false;
    int frames=0,audioBuffers=0;
    void fail(const QString &message) {
        if(finished)return;finished=true;player.stop();
        qWarning("Intro playback failed: %s",qPrintable(message));QApplication::exit(2);
    }
    void complete(bool skipped) {
        if(finished) return;
        finished=true; player.stop();
        if(test) {
            const bool valid=frames>=30 && audioBuffers>0 && captured && player.duration()>=59000 && player.duration()<=61000;
            qInfo("Intro decode test: frames=%d, audio buffers=%d, captured=%d, duration=%lld",frames,audioBuffers,captured,player.duration());
            QApplication::exit(valid?0:3); return;
        }
        if(automatic && !IntroState::finish(stateDirectory,skipped?"skipped":"completed")) qWarning("Could not save intro completion state.");
        QApplication::exit(0);
    }
protected:
    void keyPressEvent(QKeyEvent *event) override {
        if(event->key()==Qt::Key_Escape || event->key()==Qt::Key_Space) { complete(true); return; }
        QWidget::keyPressEvent(event);
    }
    void closeEvent(QCloseEvent *event) override { Q_UNUSED(event); complete(true); }
    void resizeEvent(QResizeEvent *event) override {
        QWidget::resizeEvent(event); video->setGeometry(rect());
        skip->setGeometry(width()-146,height()-62,118,36); hint->setGeometry(28,height()-58,220,28);skip->raise();hint->raise();
    }
public:
    IntroWindow(const QString &movie,QString state,bool autoPlay,bool testing,QString testOutput)
        : stateDirectory(std::move(state)),testDirectory(std::move(testOutput)),automatic(autoPlay),test(testing) {
        setWindowTitle("Welcome to Synterra 4.0");setStyleSheet("background:black;");
        setWindowFlag(Qt::FramelessWindowHint,!test); resize(1280,720);
        video=new QVideoWidget(this);video->setAspectRatioMode(Qt::KeepAspectRatio);
        skip=new QPushButton("Skip intro",this);skip->setStyleSheet("QPushButton{color:#f4ebff;background:#241631;border:1px solid #806397;border-radius:8px;}");
        hint=new QLabel("Esc or Space to skip",this);hint->setStyleSheet("color:#c3b6d2;background:transparent;");
        connect(skip,&QPushButton::clicked,this,[this]{complete(true);});
        player.setAudioOutput(test?nullptr:&audio);player.setVideoOutput(video);
        if(test) {
            player.setAudioBufferOutput(&decodedAudio);
            connect(&decodedAudio,&QAudioBufferOutput::audioBufferReceived,this,[this](const QAudioBuffer &buffer){if(buffer.isValid())++audioBuffers;});
            connect(&diagnostics,&QTimer::timeout,this,[this]{qInfo("Intro test progress: position=%lld, rate=%.1f, frames=%d, audio=%d",player.position(),player.playbackRate(),frames,audioBuffers);});diagnostics.start(5000);
        }
        // A per-application level; system volume and mute are never changed.
        audio.setVolume(.65);if(test)audio.setMuted(true);
        connect(&player,&QMediaPlayer::errorOccurred,this,[this](QMediaPlayer::Error,const QString &message){fail(message);});
        connect(&player,&QMediaPlayer::playbackStateChanged,this,[this](QMediaPlayer::PlaybackState state){if(state==QMediaPlayer::PlayingState)startup.stop();});
        connect(&player,&QMediaPlayer::mediaStatusChanged,this,[this](QMediaPlayer::MediaStatus status){if(status==QMediaPlayer::EndOfMedia)complete(false);});
        connect(video->videoSink(),&QVideoSink::videoFrameChanged,this,[this](const QVideoFrame &frame){
            if(!frame.isValid())return;++frames;
            if(test && !captured && player.position()>=46000 && !testDirectory.isEmpty()) {QDir().mkpath(testDirectory);captured=frame.toImage().save(testDirectory+"/intro-reveal.png");}
        });
        startup.setSingleShot(true);connect(&startup,&QTimer::timeout,this,[this]{fail("Video did not start in time.");});startup.start(15000);
        watchdog.setSingleShot(true);connect(&watchdog,&QTimer::timeout,this,[this]{fail("Playback exceeded its time limit.");});watchdog.start(test?45000:75000);
        player.setSource(QUrl::fromLocalFile(movie));if(test)player.setPlaybackRate(4);
        QTimer::singleShot(0,&player,&QMediaPlayer::play);
    }
};

int main(int argc,char **argv) {
    QApplication app(argc,argv);app.setOrganizationName("Synterra");app.setApplicationName("FirstLogin");
    const auto args=app.arguments();const bool automatic=args.contains("--autostart"),test=args.contains("--playback-test");
    if(geteuid()==0 && !test) {qWarning("Run the intro from a regular desktop account.");return 2;}
    const auto state=QStandardPaths::writableLocation(QStandardPaths::StateLocation);
    if(!IntroState::eligible(automatic,QFileInfo::exists("/run/archiso"),IntroState::completed(state)))return 0;
    std::unique_ptr<QLockFile> lock;
    if(automatic) {if(!QDir().mkpath(state))return 2;lock=std::make_unique<QLockFile>(state+"/intro.lock");lock->setStaleLockTime(0);if(!lock->tryLock())return 0;}
    QString movie="/usr/share/synterra/intro/amethyst-3015.mp4",output;
    if(test) {const auto i=args.indexOf("--playback-test");if(i+2>=args.size())return 2;movie=args.at(i+1);output=args.at(i+2);}
    if(!QFileInfo(movie).isFile()) {qWarning("Intro movie is missing.");return 2;}
    IntroWindow window(movie,state,automatic,test,output);if(test)window.show();else window.showFullScreen();
    return app.exec();
}
