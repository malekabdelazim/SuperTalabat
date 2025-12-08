#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include <QTimer>
#include <QKeyEvent>

class TalabatDriver;

class GameScene : public QGraphicsScene {
    Q_OBJECT
public:
    GameScene(QObject *parent = nullptr);
    void start(); // starts timer
    void stop();  // stops timer
    void buildLevel1();
    void buildLevel2();
    void buildLevel3();
    void buildLevel4();
    void buildLevel5();

    void setGameObjectsVisible(bool visible);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

public slots:
    void update();

private:
    QTimer *timer;
    TalabatDriver *tayar;
};

#endif // GAMESCENE_H
