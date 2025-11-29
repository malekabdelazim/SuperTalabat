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

class Game : public QGraphicsView {
    Q_OBJECT
public:
    int getLives() const { return lives; }
    Game(QWidget *parent = nullptr);

    void gameOver();
    void victory();
    void onLevel1Complete();

    void increaseScore(int amount);
    void decreaseHealth();

    void updateHUDPosition(qreal x, qreal y);

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    GameScene *currentScene;
    QGraphicsTextItem *scoreText;
    QGraphicsTextItem *livesText;
    QGraphicsPixmapItem *OverImage;
    QGraphicsPixmapItem *startImage;
    QGraphicsPixmapItem *level1CompleteImage;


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
