#include "Game.h"
#include <QFont>
#include <QBrush>
#include <QGraphicsTextItem>

extern Game *game;

Game::Game(QWidget *parent) : QGraphicsView(parent) {
    //setup window
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFixedSize(1080, 700);

    // initialize logic
    score = 0;
    lives = 3;
    isGameActive = false;

    //create scene
    currentScene = new GameScene(this);
    setScene(currentScene);
    currentScene->setGameObjectsVisible(false);
    centerOn(100, 600);

    //create camera position (HUD)
    scoreText = new QGraphicsTextItem("Score: 0");
    scoreText->setDefaultTextColor(Qt::blue);
    scoreText->setFont(QFont("Arial", 18, QFont::Bold));
    scoreText->setZValue(100);
    currentScene->addItem(scoreText);

    livesText = new QGraphicsTextItem("Lives: 3");
    livesText->setDefaultTextColor(Qt::red);
    livesText->setFont(QFont("Arial", 18, QFont::Bold));
    livesText->setZValue(100);
    currentScene->addItem(livesText);

    updateHUDPosition(0,0);
    OverImage = new QGraphicsPixmapItem(QPixmap(":/Graphics/graphics/gameover.png"));
    OverImage->setVisible(false); // Hide it until Game Over
    currentScene->addItem(OverImage);

    //create start image
    startImage = new QGraphicsPixmapItem(QPixmap(":/Graphics/graphics/startButton.png"));
    startImage->setZValue(101);

    // center it in the 1080x500 window
    qreal w = startImage->pixmap().width();
    qreal h = startImage->pixmap().height();
    startImage->setPos((1080 - w) / 2, (500 - h) / 2);
    currentScene->addItem(startImage);

    level1CompleteImage = nullptr;

    //sounds
    musicPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);

    musicPlayer->setAudioOutput(audioOutput);

    audioOutput->setVolume(1.0f);  // 0.0–1.0
    musicPlayer->setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/bgSound.mp3")));
    musicPlayer->setLoops(QMediaPlayer::Infinite);

    musicPlayer->play();

    gameOverSound.setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/gameoverSound.wav")));
    gameOverSound.setVolume(0.8f);
    levelCompleteSound.setSource(QUrl(QStringLiteral("qrc:/Audio/Audio/levelComplete.wav")));
    levelCompleteSound.setVolume(0.8f);
}

void Game::updateHUDPosition(qreal x, qreal y) {
    if(scoreText) scoreText->setPos(x + 20, y + 20);
    if(livesText) livesText->setPos(x + 20, y + 50);
}


void Game::mousePressEvent(QMouseEvent *event) {
    if (!isGameActive) {
        if (OverImage) {
            OverImage->setVisible(false);
        }
        if (lives <= 0 ) {
            score = 0;
            lives = 3;
            increaseScore(0); // Update text
            livesText->setPlainText("Lives: 3");
            currentScene->buildLevel1(); // Reset positions
        }

        isGameActive = true;

        if (startImage && startImage->scene() != nullptr) {
            currentScene->removeItem(startImage);
        }


        currentScene->setGameObjectsVisible(true);
        currentScene->start();
    }

    QGraphicsView::mousePressEvent(event);
}

void Game::increaseScore(int amount) {
    score += amount;
    scoreText->setPlainText("Score: " + QString::number(score));
}

void Game::decreaseHealth() {
    lives--;
    livesText->setPlainText("Lives: " + QString::number(lives));

    if (lives <= 0) {
        gameOver();
    }
}

void Game::gameOver() {
    isGameActive = false;
    currentScene->stop();
    gameOverSound.play();


    qreal w = OverImage->pixmap().width();
    qreal h = OverImage->pixmap().height();
    OverImage->setZValue(101);
    QPointF center = mapToScene(viewport()->rect().center());
    OverImage->setPos(center.x() - w / 2, center.y() - h / 2);
    OverImage->setVisible(true);

}

void Game::onLevel1Complete(){
    if(isGameActive){
        isGameActive=false;
        currentScene->stop();
    }

    if(!level1CompleteImage){
        level1CompleteImage = new QGraphicsPixmapItem(QPixmap(":/Graphics/graphics/L1Complete.png"));
        level1CompleteImage -> setZValue(200);
        currentScene->addItem(level1CompleteImage);
        audioOutput->setVolume(0.5f);  // 0.0–1.0
        levelCompleteSound.play();
    }
    QPointF center = mapToScene(viewport()->rect().center());
    qreal w = level1CompleteImage->pixmap().width();
    qreal h = level1CompleteImage->pixmap().height();
    level1CompleteImage -> setPos(center.x() - w / 2, center.y() - h / 2);
    level1CompleteImage->setVisible(true);
    QTimer::singleShot(3000, this, &Game::startLevel2);

}
void Game::startLevel2() {
    // 1. Hide the victory image
    if (level1CompleteImage) {
        level1CompleteImage->setVisible(false);
    }

    // 2. Clear Level 1 and Build Level 2
    // (Ensure you implemented buildLevel2 in GameScene from the previous step!)
    currentScene->buildLevel2();

    // 3. Reset HUD/Camera
    // We need to find the new player to center the camera on them
    centerOn(100, 600); // Approximate start pos
    updateHUDPosition(100, 600);

    // 4. Restart the Game Loop
    isGameActive = true;
    currentScene->start();
}
void Game::increaseHealth() {
    if (lives < 3) {
        lives++;
        livesText->setPlainText("Lives: " + QString::number(lives));
    }
}
