#pragma once
// MEMBER 2
#include <QMainWindow>
#include <optional>

class GameController;
enum class Level;
class QComboBox;
class QHBoxLayout;
class QGridLayout;
class QLabel;
class QTimer;

class MainWindow : public QMainWindow {
public:
    MainWindow();
private:
    QWidget* createPanel();
    QGridLayout* createPlayerRows(QWidget* panel);
    std::optional<Level> selectedLevel() const;
    void startGame();
    void refreshStatus();
    void refreshHint();

    GameController* controller;
    QComboBox* mode;
    QComboBox* difficulty;
    QLabel* status;
    QLabel* hint;
    QLabel* names[2];
    QLabel* counts[2];
    QHBoxLayout* supplies[2];
    QTimer* dismiss;
    std::optional<Level> activeLevel = std::nullopt;
};
