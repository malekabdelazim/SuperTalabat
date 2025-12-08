#include "gamescene.h"
#include "talabatdriver.h"
#include "Omara.h"
#include "collectible.h"
#include "enemy.h"
#include "Kameen.h"
#include "koshk.h"
#include "Toktok.h"
#include "Vase.h"
#include "Geneh.h"
#include "Platform.h"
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

////////////////////////////////////LEVELS/////////////////////

void GameScene::buildLevel1() {
    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/bg.png")));

    // CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for (auto item : list) {
        if (dynamic_cast<GameObject*>(item) ||
            dynamic_cast<TalabatDriver*>(item) ||
            dynamic_cast<Collectible*>(item) ||
            dynamic_cast<Geneh*>(item)) {
            removeItem(item);
            delete item;
        }
    }

    // PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // ENEMIES – simple, well-spaced
    //addItem(new Toktok(900,  712, 160));   // first basic obstacle
    addItem(new Toktok(1800, 712, 150));   // mid-level
    addItem(new Toktok(2600, 712, 180));   // near end

    // COINS (Geneh) – safe & slightly risky
    addItem(new Geneh(650,  450));         // easy pickup on the way
    addItem(new Geneh(1700, 450));         // requires a small jump

    // SIMPLE PLATFORM to teach jumping
    // (Assumes you have Platform class inheriting GameObject)

    // EXIT
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(),
                     700  - building->pixmap().height() - 40);
    addItem(building);
}

void GameScene::buildLevel2() {
    // CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for (auto item : list) {
        if (dynamic_cast<GameObject*>(item) ||
            dynamic_cast<TalabatDriver*>(item) ||
            dynamic_cast<Collectible*>(item)) {
            removeItem(item);
            delete item;
        }
    }

    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/alex.png")));

    // PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // ENEMIES
    addItem(new Toktok(800,  712, 140));    // warm-up
    addItem(new Toktok(2100, 712, 180));    // before slow zone

    // FIRST KAMEEN – with a safe line & power-up before it
    addItem(new Kameen(2400, 650));         // on the ground

    // PLATFORM BEFORE KAMEEN so player can jump over if they want


    // POWER-UP (Koshk) placed slightly before the hard section
    addItem(new Koshk(1600, 650));

    // SMALL REWARD ABOVE KAMEEN
    addItem(new Geneh(2460, 460));          // risky coin

    // EXIT
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(),
                     700  - building->pixmap().height() - 40);
    addItem(building);
}

void GameScene::buildLevel3() {
    // CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for (auto item : list) {
        if (dynamic_cast<GameObject*>(item) ||
            dynamic_cast<TalabatDriver*>(item) ||
            dynamic_cast<Collectible*>(item)) {
            removeItem(item);
            delete item;
        }
    }

    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/zamalek.png")));

    // PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // EARLY ENEMY + COIN
    addItem(new Toktok(700,  712, 160));
    addItem(new Geneh(900,  520));

    // FIRST SLOW-DOWN KAMEEN WITH PLATFORM ROUTE
    addItem(new Kameen(1500, 650));
              // reward for using platform

    // MID-SECTION: harder Toktok + coin bait
    addItem(new Toktok(2200, 712, 200));
    addItem(new Geneh(2050, 420));           // higher jump

    // POWER-UP farther into the level
    addItem(new Koshk(2350, 650));

    // SECOND KAMEEN NEAR END
    addItem(new Kameen(2800, 650));


    // LATE ENEMY
    addItem(new Toktok(3300, 712, 220));

    // EXIT
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(),
                     700  - building->pixmap().height() - 40);
    addItem(building);
}

void GameScene::buildLevel4() {
    // CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for (auto item : list) {
        if (dynamic_cast<GameObject*>(item) ||
            dynamic_cast<TalabatDriver*>(item) ||
            dynamic_cast<Collectible*>(item)) {
            removeItem(item);
            delete item;
        }
    }

    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/korba.png")));

    // PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // EARLY PRESSURE: two ground enemies
    addItem(new Toktok(600,  712, 180));
    addItem(new Toktok(1200, 712, 200));

    // PLATFORM PATH with coin


    addItem(new Geneh(1450, 460));

    // DOUBLE KAMEEN ZONE
    addItem(new Kameen(1900, 650));
    addItem(new Kameen(2300, 650));

    // PLATFORM OVER SECOND KAMEEN + RISKY COIN


    // ONLY ONE POWER-UP, later in level
    addItem(new Koshk(2700, 650));

    // LATE ENEMIES
    addItem(new Toktok(2850, 712, 220));
    addItem(new Toktok(3300, 712, 250));

    // EXIT
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(),
                     700  - building->pixmap().height() - 40);
    addItem(building);
}

void GameScene::buildLevel5() {
    // CLEAR PREVIOUS LEVEL
    QList<QGraphicsItem*> list = items();
    for (auto item : list) {
        if (dynamic_cast<GameObject*>(item) ||
            dynamic_cast<TalabatDriver*>(item) ||
            dynamic_cast<Collectible*>(item)) {
            removeItem(item);
            delete item;
        }
    }

    setBackgroundBrush(QBrush(QImage(":/Graphics/graphics/luxor.png")));

    // PLAYER
    tayar = new TalabatDriver();
    tayar->setPos(100, 0);
    addItem(tayar);
    tayar->setFlag(QGraphicsItem::ItemIsFocusable);
    tayar->setFocus();

    // TIGHT EARLY SECTION
    addItem(new Toktok(650,  712, 200));
    addItem(new Geneh(800,  520));

    // FIRST PLATFORM CHAIN
        // high reward

    // HAZARDS: use Vase as tougher ground enemies
    addItem(new Vase(1700,  712));
    addItem(new Vase(2100,  712));

    // KAMEEN + PLATFORM ABOVE
    addItem(new Kameen(2350, 650));


    // ONLY ONE LATE POWER-UP – high risk, near hazards
    addItem(new Koshk(2500, 650));

    // FINAL GAUNTLET

    addItem(new Vase(3000, 712));
    addItem(new Geneh(3050, 460));       // last risky coin

    // EXIT
    Omara* building = new Omara();
    building->setPos(4000 - building->pixmap().width(),
                     700  - building->pixmap().height() - 40);
    addItem(building);
}
