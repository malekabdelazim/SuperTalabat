#include "gamescene.h"
#include "talabatdriver.h"
#include "block.h"
#include "Omara.h"
#include "enemy.h"
#include "collectible.h"
#include "game.h"
#include "gameobject.h"
#include <QGraphicsView>
#include <QBrush>
#include <QImage>

extern Game* game;

GameScene::GameScene(QObject *parent) : QGraphicsScene(parent) {

    setSceneRect(0,0,4000, 700);
    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/bg.png")));

    buildLevel1();

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GameScene::update);
}

void GameScene::start() {
    timer->start(16);
    if (tayar) tayar->setFocus();
}

void GameScene::stop() {
    timer->stop();
}

void GameScene::buildLevel1() {
    QList<QGraphicsItem*> list = items();
    for(auto item : list){
        // if item is a game object -> dlete it
        if(dynamic_cast<GameObject*>(item) || dynamic_cast<TalabatDriver*>(item)){
            removeItem(item);
            delete item;
        }
        // remove collectibles if ther're no game objects
        else if(dynamic_cast<Collectible*>(item)){
            removeItem(item);
            delete item;
        }
    }

    //create player
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();


    // add toktoks
    Enemy *toktok1 = new Enemy(800, 712, 300);
    addItem(toktok1);

    Enemy *toktok2 = new Enemy(1600, 712, 300);
    addItem(toktok2);

    Enemy *toktok3 = new Enemy(2400,712, 400);
    addItem(toktok3);

    //add collectibles
    Collectible *geneh1 = new Collectible();
    addItem(geneh1);
    geneh1->setPos(700, 400);
    Collectible *geneh2 = new Collectible();
    addItem(geneh2);
    geneh2->setPos(2000, 300);


    //add omara
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(), 700 - building->pixmap().height()-40); // Placed at the end on the floor
    addItem(building);

}
void GameScene::update() {
    if (tayar) tayar->update();

    QList<QGraphicsItem *> itemsList = items();
    for (auto item : itemsList) {
        GameObject *obj = dynamic_cast<GameObject *>(item);
        if (obj && obj != tayar) obj->update();
    }

    // HUD
    QList<QGraphicsView *> viewsList = views();
    if (!viewsList.isEmpty()) {
        QGraphicsView* view = viewsList.first();
        view->centerOn(tayar);
        QPointF center = view->mapToScene(0,0);
        game->updateHUDPosition(center.x(), center.y());
    }
}

void GameScene::keyPressEvent(QKeyEvent *event) {
    if(timer->isActive() && tayar) tayar->keyPressEvent(event);
}

void GameScene::keyReleaseEvent(QKeyEvent *event) {
    if(timer->isActive() && tayar) tayar->keyReleaseEvent(event);
}
void GameScene::setGameObjectsVisible(bool visible)
{
    // helper func to show and hide game objects
    for (QGraphicsItem *item : items()) {
        GameObject *obj = dynamic_cast<GameObject*>(item);
        if (obj) {
            obj->setVisible(visible);
        }
    }
}
