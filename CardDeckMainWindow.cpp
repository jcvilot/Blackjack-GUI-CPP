#include "CardDeckMainWindow.h"
#include <QMessageBox>

//JCV 11-03-2025: Constructor initializes UI and shuffles the deck at start of game
CardDeckMainWindow::CardDeckMainWindow(QWidget *parent)
    : QMainWindow(parent) {

    setupUI();
    gameDeck.Shuffle();
}

//JCV 11-03-2025: Destructor
CardDeckMainWindow::~CardDeckMainWindow() {
}

//JCV 11-03-2025: function that is used to calculate score
int CardDeckMainWindow::calculateScore(const std::vector<Card>& hand) {
    int score = 0;
    int aceCount = 0;

    for (const Card& card : hand) {
        int rankIndex = card.GetValue().toInt();
        int cardValue = 0;

        if (rankIndex == 0) {
            //JCV 11-03-2025: Ace found, initially treat as 11
            cardValue = 11;
            aceCount++;
        } else if (rankIndex >= 9) {
            //JCV 11-03-2025: Face cards (10, J, Q, K), worth 10
            cardValue = 10;
        } else {
            //JCV 11-03-2025: Number cards 2-9
            cardValue = rankIndex + 1;
        }

        score += cardValue;
    }

    //JCV 11-03-2025: Adjust for Aces if score exceeds 21
    while (score > 21 && aceCount > 0) {
        score -= 10;
        aceCount--;
    }

    return score;
}

//JCV 11-03-2025: read game score and declare winner
void CardDeckMainWindow::checkWinCondition(bool playerStood) {
    int playerTotal = calculateScore(playerHand);
    int dealerTotal = calculateScore(dealerHand);
    QString message = "";
    bool gameOver = false;

    if (playerTotal > 21) {
        message = "Bust! You went over 21. Dealer Wins.";
        gameOver = true;
    } else if (dealerTotal > 21) {
        message = "Dealer Busts! You Win!";
        gameOver = true;
    } else if (playerStood) {
        gameOver = true;
        if (playerTotal > dealerTotal) {
            message = "You Win! (" + QString::number(playerTotal) + " vs " + QString::number(dealerTotal) + ")";
        } else if (playerTotal < dealerTotal) {
            message = "Dealer Wins. (" + QString::number(playerTotal) + " vs " + QString::number(dealerTotal) + ")";
        } else {
            message = "Push (Tie).";
        }
    }

    if (gameOver) {
        statusLabel->setText(message);
        dealButton->setEnabled(true);
        hitButton->setEnabled(false);
        standButton->setEnabled(false);

        //JCV 11-04-2025: Reveal the dealer's hidden card at end of game
        updateDisplay(true);

        if(message.contains("You Win")){
            if(winSound->status() == QSoundEffect::Ready){
                winSound->play();
            }
        }
        else if (message.contains("Dealer Wins") || message.contains("Bust")){
            if(loseSound->status() == QSoundEffect::Ready){
                loseSound->play();
            }
        }
    }
}

//JCV 11-04-2025: Begins the logic for a new game
void CardDeckMainWindow::on_dealButton_clicked() {
    playerHand.clear();
    dealerHand.clear();
    statusLabel->setText("Player's Turn");

    if (gameDeck.size() < 10) {
        gameDeck = Deck();
        gameDeck.Shuffle();
    }

    playerHand.push_back(gameDeck.Deal());
    dealerHand.push_back(gameDeck.Deal());
    playerHand.push_back(gameDeck.Deal());
    dealerHand.push_back(gameDeck.Deal());

    updateDisplay(false);

    dealButton->setEnabled(false);
    hitButton->setEnabled(true);
    standButton->setEnabled(true);

    if (calculateScore(playerHand) == 21) {
        checkWinCondition(true);
    }

    //JCV 11-07-2025: sound effect for new game
    if (newGameSound->status() == QSoundEffect::Ready)
    {
        newGameSound->play();
    }
}

//JCV 11-04-2025: Handles player request for another card
void CardDeckMainWindow::on_hitButton_clicked() {
    playerHand.push_back(gameDeck.Deal());
    updateDisplay(false);

    if (calculateScore(playerHand) > 21) {
        checkWinCondition(false);
    }

    //JCV 11-07-2025: sound effect for card flip
    if (flipSound->status() == QSoundEffect::Ready)
    {
        flipSound->play();
    }
}

//JCV 11-04-2025: player turn ends and dealer beginswith player pressing stand
void CardDeckMainWindow::on_standButton_clicked() {
    while (calculateScore(dealerHand) < 17) {
        dealerHand.push_back(gameDeck.Deal());
    }
    checkWinCondition(true);
}

//JCV 11-04-2025: updates the display for a new game
void CardDeckMainWindow::updateDisplay(bool showDealerHoleCard) {
    auto clearLayout = [](QLayout* layout) {
        QLayoutItem* child;
        while ((child = layout->takeAt(0)) != 0) {
            delete child->widget();
            delete child;
        }
    };

    clearLayout(playerHandLayout);
    clearLayout(dealerHandLayout);

    //JCV 11-04-2025: player hand
    for (const Card& card : playerHand) {
        QLabel *cardLabel = new QLabel(this);
        QString path = getCardImagePath(card);
        QPixmap pix(path);

        if (pix.isNull()) {
            cardLabel->setText(path);
        } else {
            cardLabel->setPixmap(pix.scaled(80, 110, Qt::KeepAspectRatio));
        }
        playerHandLayout->addWidget(cardLabel);
    }
    playerScoreLabel->setText("Player: " + QString::number(calculateScore(playerHand)));

    //JCV 11-04-2025: dealer logic
    int dealerScore = 0;
    for (size_t i = 0; i < dealerHand.size(); ++i) {
        QLabel *cardLabel = new QLabel(this);

        if (i == 0 && !showDealerHoleCard) {

            QPixmap backPix(":/images/card_back.png");
            if (backPix.isNull()) cardLabel->setText("[?]");
            else cardLabel->setPixmap(backPix.scaled(80, 110, Qt::KeepAspectRatio));
        } else {
            QString path = getCardImagePath(dealerHand[i]);
            QPixmap pix(path);
            if (pix.isNull()) cardLabel->setText(path);
            else cardLabel->setPixmap(pix.scaled(80, 110, Qt::KeepAspectRatio));
        }
        dealerHandLayout->addWidget(cardLabel);
    }

    if (showDealerHoleCard) {
        dealerScoreLabel->setText("Dealer: " + QString::number(calculateScore(dealerHand)));
    } else {
        dealerScoreLabel->setText("Dealer: ?");
    }
}

//JCV 11-04-2025: Constructs file path based on RANK_SUIT format
QString CardDeckMainWindow::getCardImagePath(const Card& card) {
    //JCV 11-03-2025: Get string values
    QString rank = QString::fromStdString(card.GetValue().toString());
    QString suit = QString::fromStdString(card.GetSuit().toString());

    QString resourcePrefix = ":/CardImages/";
    QString filename = resourcePrefix + rank + "_" + suit + ".png";

    return filename;
}

//JCV 11-05-2025: Sets up the initial layout and widget properties
void CardDeckMainWindow::setupUI() {
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    statusLabel = new QLabel("Welcome to Blackjack", this);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-size: 18px; font-weight: bold;");

    dealerScoreLabel = new QLabel("Dealer: 0", this);
    dealerHandLayout = new QHBoxLayout();

    playerScoreLabel = new QLabel("Player: 0", this);
    playerHandLayout = new QHBoxLayout();

    dealButton = new QPushButton("New Game", this);
    hitButton = new QPushButton("Hit", this);
    standButton = new QPushButton("Stand", this);

    hitButton->setEnabled(false);
    standButton->setEnabled(false);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addWidget(dealButton);
    btnLayout->addWidget(hitButton);
    btnLayout->addWidget(standButton);

    connect(dealButton, &QPushButton::clicked, this, &CardDeckMainWindow::on_dealButton_clicked);
    connect(hitButton, &QPushButton::clicked, this, &CardDeckMainWindow::on_hitButton_clicked);
    connect(standButton, &QPushButton::clicked, this, &CardDeckMainWindow::on_standButton_clicked);

    mainLayout->addWidget(dealerScoreLabel);
    mainLayout->addLayout(dealerHandLayout);
    mainLayout->addStretch();
    mainLayout->addWidget(playerScoreLabel);
    mainLayout->addLayout(playerHandLayout);
    mainLayout->addStretch();
    mainLayout->addWidget(statusLabel);
    mainLayout->addLayout(btnLayout);

    //JCV 11-06-2025:uses a styelsheet to add more personality to the game table and buttons for playing
    this->setStyleSheet("QMainWindow { background-color: #0d4516; }");
    QString labelStyle = "QLabel { color: white; font-weight: bold; font-size: 16px; }";
    dealerScoreLabel->setStyleSheet(labelStyle);
    playerScoreLabel->setStyleSheet(labelStyle);
    statusLabel->setStyleSheet("QLabel { color: #f2e02e; font-size: 20px; font-weight: bold; }");
    QString btnStyle = "QPushButton { "
                       "  background-color: ##9e9e9e; border-radius: 10px; padding: 10px; font-weight: bold;"
                       "}"
                       "QPushButton:hover { background-color: #ffffff; }"
                       "QPushButton:disabled { background-color: #555555; color: #888888; }";
    dealButton->setStyleSheet(btnStyle);
    hitButton->setStyleSheet(btnStyle);
    standButton->setStyleSheet(btnStyle);


    //JCV 11-07-2025:added sound effects for certain gameplay conditions
    QString soundPrefix = ":/CardImages/";

    flipSound = new QSoundEffect(this);
    flipSound -> setSource(QUrl :: fromLocalFile(soundPrefix + "card-slide-1.wav"));
    flipSound->setVolume(0.5f);

    newGameSound = new QSoundEffect(this);
    newGameSound -> setSource(QUrl :: fromLocalFile(soundPrefix + "cards-pack-open-1.wav"));
    newGameSound->setVolume(0.5f);

    winSound = new QSoundEffect(this);
    winSound -> setSource(QUrl :: fromLocalFile(soundPrefix + "mixkit-retro-game-notification-212.wav"));
    winSound->setVolume(0.5f);

    loseSound = new QSoundEffect(this);
    loseSound -> setSource(QUrl :: fromLocalFile(soundPrefix + "mixkit-retro-arcade-game-over-470.wav"));
    loseSound->setVolume(0.5f);

}
