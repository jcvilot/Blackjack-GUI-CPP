#ifndef CARDDECKMAINWINDOW_H
#define CARDDECKMAINWINDOW_H

#include <QMainWindow>
#include <QtWidgets>
#include <vector>
#include "Card.h"
#include "Deck.h"
//JCV 11-07-2025: added include statement that will enable sound effects
#include <QSoundEffect>

//JCV 11-03-2025: Main window class inheriting from QMainWindow to manage the Blackjack game interface and logic
class CardDeckMainWindow : public QMainWindow {
    Q_OBJECT

public:
    //JCV 11-03-2025: Constructor to initialize the main window and UI components
    CardDeckMainWindow(QWidget *parent = nullptr);

    //JCV 11-03-2025: Destructor to clean up resources
    ~CardDeckMainWindow();

private slots:
    //JCV 11-03-2025: Slot to handle the 'New Game' button click, resets state and deals cards
    void on_dealButton_clicked();

    //JCV 11-03-2025: Slot to handle the 'Hit' button click, adds a card to player hand
    void on_hitButton_clicked();

    //JCV 11-03-2025: Slot to handle the 'Stand' button click, ends player turn and runs dealer logic
    void on_standButton_clicked();

private:
    //JCV 11-03-2025: Central widget container for the window
    QWidget *centralWidget;

    //JCV 11-03-2025: Layouts to horizontally align card images for dealer and player
    QHBoxLayout *dealerHandLayout;
    QHBoxLayout *playerHandLayout;

    //JCV 11-03-2025: Labels to display numerical scores and game status messages
    QLabel *dealerScoreLabel;
    QLabel *playerScoreLabel;
    QLabel *statusLabel;

    //JCV 11-03-2025: Interactive buttons for game control
    QPushButton *dealButton;
    QPushButton *hitButton;
    QPushButton *standButton;

    //JCV 11-03-2025: Deck object to manage the 52 cards
    Deck gameDeck;

    //JCV 11-03-2025: Vectors to store the Card objects currently held by player and dealer
    std::vector<Card> playerHand;
    std::vector<Card> dealerHand;

    //JCV 11-03-2025: Helper function to build the UI elements programmatically
    void setupUI();

    //JCV 11-03-2025: Helper function to refresh the visual card display and scores
    void updateDisplay(bool showDealerHoleCard);

    //JCV 11-03-2025: Logic to calculate the total value of a hand, handling Aces as 1 or 11
    int calculateScore(const std::vector<Card>& hand);

    //JCV 11-03-2025: Logic to determine the winner based on scores and bust status
    void checkWinCondition(bool playerStood);

    //JCV 11-03-2025: Helper to construct the resource path string for a specific card image
    QString getCardImagePath(const Card& card);

    //JCV 11-07-2025: sound effects for gameplay

    QSoundEffect *flipSound;
    QSoundEffect *newGameSound;
    QSoundEffect *winSound;
    QSoundEffect *loseSound;
};

#endif // CARDDECKMAINWINDOW_H
