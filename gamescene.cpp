#include "gamescene.h"
#include "talabatdriver.h"
#include "Omara.h"
#include "collectible.h"
#include "enemy.h"
#include "Kameen.h"
#include "koshk.h"
#include "Toktok.h"
#include "Geneh.h"
#include "game.h"
#include "gameobject.h"
#include <QGraphicsView>
#include <QBrush>
#include <QImage>

extern Game* game;

GameScene::GameScene(QObject *parent) : QGraphicsScene(parent) {

    setSceneRect(0,0,4000, 700);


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
     setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/bg.png")));
    QList<QGraphicsItem*> list = items();
    for(auto item : list){
        // if item is a game object -> dlete it
        if(dynamic_cast<GameObject*>(item) || dynamic_cast<TalabatDriver*>(item)){
            removeItem(item);
            delete item;
        }
        // remove Genehs if ther're no game objects
        else if(dynamic_cast<Geneh*>(item)){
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
    Toktok *toktok1 = new Toktok(800, 712, 300);
    addItem(toktok1);

    Toktok *toktok2 = new Toktok(1600, 712, 300);
    addItem(toktok2);

    Toktok *toktok3 = new Toktok(2400,712, 400);
    addItem(toktok3);

    //add Genehs
    Geneh *geneh1 = new Geneh(700, 400);
    addItem(geneh1);
    Geneh *geneh2 = new Geneh(2000,300);
    addItem(geneh2);


    //add omara
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(), 700 - building->pixmap().height()-40); // Placed at the end on the floor
    addItem(building);

}
void GameScene::buildLevel2() {
    // 1. CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for(auto item : list){
        // Clean up everything except maybe background, or just clear all logic items
        if(dynamic_cast<GameObject*>(item) || dynamic_cast<TalabatDriver*>(item) || dynamic_cast<Collectible*>(item)){
            removeItem(item);
            delete item;
        }
    }
   setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/alex.png")));
    // 2. CREATE PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0); // Start position
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // 3. ADD KAMEEN (Stationary Enemies)
    // Place them on the floor (Y ~ 700 - height)
    addItem(new Kameen(800, 700));
    addItem(new Kameen(1500, 700));
    addItem(new Kameen(2200, 700));

    // 4. ADD KOSHK (Power Ups)

    addItem(new Koshk(2500, 600)); // On ground

    // 5. ADD TOKTOKS (Standard Enemies for difficulty)
    addItem(new Toktok(1800, 712, 200));

    // 6. ADD EXIT (Omara)
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(), 700 - building->pixmap().height() - 40);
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
