#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QTimer>
#include <QKeyEvent>

class TalabatDriver; // Forward declaration

class GameScene : public QGraphicsScene {
    Q_OBJECT
public:
    GameScene(QObject *parent = nullptr);
    void start(); // Starts the timer
    void stop();  // Stops the timer
    void buildLevel1();
    void setGameObjectsVisible(bool visible);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

public slots:
    void update(); // The Game Loop

private:
    QTimer *timer;
    TalabatDriver *tayar;
};

#endif // GAMESCENE_H
