#pragma once
#include <QMainWindow>
#include <array>
#include <optional>

class GameController;
enum class Level;
class QComboBox;
class QHBoxLayout;
class QGridLayout;
class QLabel;
class QPushButton;
class QTimer;

class MainWindow : public QMainWindow {
public:
    MainWindow();
private:
    class ResultOverlay;
    QWidget* createPanel();
    QGridLayout* createPlayerRows(QWidget* panel);
    std::array<std::optional<Level>, 2> selectedLevels() const;
    QString levelName(Level level) const;
    void updateModeControls();
    void startGame();
    void saveGame();
    void loadGame();
    void refreshStatus();
    void refreshHint();
    void dismissResult();

    GameController* controller;
    QComboBox* mode;
    QComboBox* difficulty;
    QComboBox* opponentDifficulty;
    QLabel* levelLabel;
    QLabel* opponentLevelLabel;
    QPushButton* reset;
    QPushButton* undoButton;
    QPushButton* redoButton;
    QPushButton* pauseButton;
    QPushButton* saveButton;
    QPushButton* loadButton;
    ResultOverlay* result;
    bool resultAnnounced = false;
    QLabel* status;
    QLabel* hint;
    QLabel* names[2];
    QLabel* counts[2];
    QHBoxLayout* supplies[2];
    QTimer* dismiss;
    std::array<std::optional<Level>, 2> activeLevels{};
};
