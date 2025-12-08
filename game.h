#ifndef GAME_H
#define GAME_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QMouseEvent>
#include <QMediaPlayer>
#include <QAudioOutput>
#include "gamescene.h"
#include <QSoundEffect>
#include <QTimer>

class Game : public QGraphicsView {
    Q_OBJECT
public:
    int getLives() const { return lives; }
    Game(QWidget *parent = nullptr);

    int currentLevel;
    void onLevelExit();

    void gameOver();
    void victory();
    void onLevel1Complete();
    void onLevel2Complete();
    void onLevel3Complete();
    void onLevel4Complete();
    //void onLevel5Complete();


    void increaseScore(int amount);
    void decreaseHealth();
    void increaseHealth();

    void updateHUDPosition(qreal x, qreal y);
public slots:
    void startLevel2();
    void startLevel3();
    void startLevel4();
    void startLevel5();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    GameScene *currentScene;
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *livesText;
    QGraphicsPixmapItem *OverImage;
    QGraphicsPixmapItem *startImage;
    QGraphicsPixmapItem *level1CompleteImage, *level2CompleteImage, *level3CompleteImage, *level4CompleteImage, *level5CompleteImage;


    int score;
    int lives;
    bool isGameActive;

    //sounds
    QMediaPlayer *musicPlayer;
    QAudioOutput *audioOutput;
    QSoundEffect gameOverSound;
    QSoundEffect levelCompleteSound;
};

#endif // GAME_H
