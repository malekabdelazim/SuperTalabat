#include "gamescene.h"
#include "talabatdriver.h"
#include "block.h"
#include "MysteryBlock.h" // New
#include "Omara.h"        // New
#include "Floor.h"
#include "enemy.h"
#include "collectible.h"
#include "game.h" // Needed to access HUD updater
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
        // If the item is a GameObject (like Floor, Enemy, Block), delete it
        if(dynamic_cast<GameObject*>(item) || dynamic_cast<TalabatDriver*>(item)){
            removeItem(item);
            delete item;
        }
        // Also remove Collectibles if they aren't GameObjects (adjust if needed)
        else if(dynamic_cast<Collectible*>(item)){
            removeItem(item);
            delete item;
        }
    }

    // 1. Create Player
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus(); // Ensure focus for keys

     for (int i = 0; i < 80; i++) {
         Floor *floor = new Floor();
         floor->setPos(i * 50, 650);
         addItem(floor);
     }

   // //3. Platforms & Mystery
   //  for (int i = 0; i < 5; i++) {
   //      Block *b = new Block();
   //      b->setPos(700 + (i*50), 700);
   //      addItem(b);
   //  }
   //  MysteryBlock* mb = new MysteryBlock();
   //  mb->setPos(900, 700);
   //  addItem(mb);

    // 4. --- FIX: Add 3 Toktoks ---
    Enemy *toktok1 = new Enemy(800, 712, 300);
    addItem(toktok1);

    Enemy *toktok2 = new Enemy(1600, 712, 300);
    addItem(toktok2);

    Enemy *toktok3 = new Enemy(2400,712, 400);
    addItem(toktok3);

    //5. Collectibles
    Collectible *geneh1 = new Collectible();
    addItem(geneh1);
    geneh1->setPos(700, 400);
    Collectible *geneh2 = new Collectible();
    addItem(geneh2);
    geneh2->setPos(2000, 300);


    //6. Make sure Omara.h sets a proper image!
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

    // --- FIX: HUD Tracking & Camera ---
    QList<QGraphicsView *> viewsList = views();
    if (!viewsList.isEmpty()) {
        QGraphicsView* view = viewsList.first();
        view->centerOn(tayar);

        // Calculate where the HUD should be (top-left of current view)
        // We map (0,0) of the viewport to the scene coordinates
        QPointF center = view->mapToScene(0,0);

        // Update Game HUD position via the Game class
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
    // Iterate over all items in the scene and show/hide game objects
    for (QGraphicsItem *item : items()) {
        GameObject *obj = dynamic_cast<GameObject*>(item);
        if (obj) {
            obj->setVisible(visible);
        }
    }
}
