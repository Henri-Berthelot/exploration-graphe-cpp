#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include<QElapsedTimer>
#include <QComboBox>
#include <memory>
#include "grillewidget.h"
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"
#include "../Strategies/strategy.h"
#include "../Strategies/Randomstrategy.h"
#include "../Strategies/BFSstrategy.h"
#include "../Strategies/Astarstrategy.h"
#include "../Strategies/Greedystrategy.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
class QLabel;
class QComboBox;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSteps();
    void onStartStop();
    void onReset();

private:
    Ui::MainWindow *ui;
    void refreshView();
    Grille grille_;
    Grille grilleIni_;
    Agent agent_;

    Grillewidget* grillewidget_;
    QTimer timer_;
    bool running_;
    std::unique_ptr<Strategy> strategy_;
    QLabel* lblTime_ = nullptr;
    QLabel* lblPiece_ = nullptr;

    QElapsedTimer simTimer_;
    qint64 elapsedMs_ = 0;

    int totalPieces_ = 0;
    int piecescollecte_=0;
    int initialPieces_ = 0;


    QString formatMs(qint64 ms) const;
    void updateStatsUi();
    QComboBox* strategyCombo_ = nullptr;
    void choixStrategy();
    void resetMemeGrille();
};
#endif // MAINWINDOW_H
