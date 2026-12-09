#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QWidget>
#include <QMessageBox>
#include <QLabel>
#include <QComboBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , grille_(20,20)
    , agent_({0,0})
    , grillewidget_(nullptr)
    , running_(false)
    , grilleIni_(20,20)
{
    ui->setupUi(this);
    //Genere une grille aleatoire avec une case depart en (0,0), 60 obstacles et 10 pieces
    grille_.generateRandom({0,0}, 60, 10, std::random_device{}());
    //Copie la grille pour permettre un reset sur la même grille
    grilleIni_ = grille_;
    agent_=Agent({0,0});

    totalPieces_ = 10;
    initialPieces_ = totalPieces_;
    piecescollecte_ = 0;
    elapsedMs_ = 0;
    running_ = false;

    //Strategies par defaut : Random
    strategy_ = std::make_unique<RandomStrategy>();


    auto* central = new QWidget(this);
    setCentralWidget(central);

    //Creation du widget d'affichage et liaison avec la grille et l'agent
    grillewidget_ = new Grillewidget(this);
    grillewidget_->setModel(&grille_, &agent_);

    //Creation des boutons de controles
    auto* btnStep = new QPushButton("Step", this);
    auto* btnStartStop = new QPushButton("Start", this);
    auto* btnReset = new QPushButton("Reset", this);
    auto* btnResetMG = new QPushButton("Reset sur la meme grille", this);
    lblTime_ = new QLabel(this);
    lblPiece_ = new QLabel(this);

    //Creation de la liste deroulante des strategies disponibles
    strategyCombo_ = new QComboBox(this);
    strategyCombo_->addItem("Random");
    strategyCombo_->addItem("BFS");
    strategyCombo_->addItem("A*");
    strategyCombo_->addItem("Greedy");

    //Liaison entre les boutons de controle et les fonctions associees
    connect(btnStep, &QPushButton::clicked, this, &MainWindow::onSteps);
    connect(btnStartStop, &QPushButton::clicked, this, &MainWindow::onStartStop);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::onReset);
    connect(btnResetMG, &QPushButton::clicked, this, &MainWindow::resetMemeGrille);

    //Change la strategie en fonction du choix de l'utilisateur
    connect(strategyCombo_, &QComboBox::currentIndexChanged, this, [this](int){
        resetMemeGrille();
        choixStrategy();
    });

    //Toutes les 120ms on effectue une etape de la simulation
    timer_.setInterval(120);
    connect(&timer_, &QTimer::timeout, this, &MainWindow::onSteps);

    //On place sur la colonne de droite les boutons de controles, le timer et le nombre de piece
    auto* right = new QVBoxLayout();
    right->addWidget(strategyCombo_);
    right->addWidget(btnStep);
    right->addWidget(btnStartStop);
    right->addWidget(btnReset);
    right->addWidget(btnResetMG);
    right->addWidget(lblTime_);
    right->addWidget(lblPiece_);
    right->addSpacing(10);

    //Affichage initial des stats
    updateStatsUi();

    //S'assure que la strategy_ correspond a la strategie selectionne
    choixStrategy();

    //On place, dans la fenetre centrale, a gauche la grille et a droite les boutons
    auto* layout = new QHBoxLayout(central);
    layout->addWidget(grillewidget_, 1);
    layout->addLayout(right);

    //Reglages visuels de la fenetre
    setWindowTitle("Exploration de Graphe");
    resize(900, 650);

}

MainWindow::~MainWindow()
{
    delete ui;
}

//Demande au widget de se redessiner
void MainWindow::refreshView() {
    grillewidget_->update();
}

void MainWindow::onSteps() {
    //Si une strategie existe, on lui fait execute une etape sur la grille et l'agent
    if(strategy_) {
        strategy_->step(grille_, agent_);
    }
    //Apres le deplacement on recupere la nouvelle position de l'agent,
    Position current = agent_.getPosition();
    //ainsi que la case correspondante et on la marque comme decouverte
    Case& c = grille_.getCase(current);
    c.Decouverte();

    //Si l'agent est sur une piece, on la supprime et on augmente le compteur
    if (c.getType() == Typecase::Piece) {
        c.setType(Typecase::Vide);
        piecescollecte_++;
    }
    //Lorsque l'agent atteint l'arrivee, on arrete la simulation et le timer
    if(grille_.isArrivee(current)){
        running_ = false;
        timer_.stop();
        elapsedMs_ += simTimer_.elapsed();

        //On met à jour les stats et affiche un message recapitulatif de la simulation
        updateStatsUi();

        QMessageBox::information(this, "Simulation terminée", QString("Arrivée atteinte ! \n Temps: %1 \n Pièces: %2/%3")
                                                                  .arg(formatMs(elapsedMs_))
                                                                  .arg(piecescollecte_)
                                                                .arg(totalPieces_));
    }

    updateStatsUi();
    refreshView();
}

//Inverse l'etat de la simulation, si arrete->demarre, si en cours->l'arrete
void MainWindow::onStartStop() {
    running_ = !running_;
    if(running_) {
        simTimer_.restart();
        timer_.start();
    }
    else {
        elapsedMs_ += simTimer_.elapsed();
        timer_.stop();
    }
    updateStatsUi();
}


void MainWindow::onReset(){
    //Arrete completement la simulation
    running_ = false;
    timer_.stop();
    simTimer_.invalidate();
    //Cree une nouvelle grille aleatoire
    const int nbPieces = 10;
    const int nbObstacles = 60;
    grille_.generateRandom({0,0}, nbObstacles, nbPieces);
    //Copie la nouvelle grille et remet l'agent au depart
    grilleIni_ = grille_;
    agent_ = Agent({0,0});

    //Reinitialise les stats
    totalPieces_ = nbPieces;
    initialPieces_ = nbPieces;
    piecescollecte_ = 0;
    elapsedMs_ = 0;

    updateStatsUi();
    choixStrategy();
    refreshView();
}

void MainWindow::resetMemeGrille(){
    running_ = false;
    timer_.stop();
    simTimer_.invalidate();
    //On restaure la grille enregistrer
    grille_ = grilleIni_;
    agent_ = Agent({0,0});
    totalPieces_ = initialPieces_;
    piecescollecte_ = 0;

    elapsedMs_ = 0;

    updateStatsUi();
    refreshView();
}

//Fonction qui convertit et met en forme le timer
QString MainWindow::formatMs(qint64 ms) const {
    const qint64 totalSeconds = ms/1000;
    const int minutes = int (totalSeconds/60);
    const int secondes = int(totalSeconds %60);
    const int centi = int((ms %1000)/10);

    return QString("%1:%2.%3")
        .arg(minutes, 2, 10, QChar('0'))
        .arg(secondes, 2, 10, QChar('0'))
        .arg(centi, 2, 10, QChar('0'));
}

//Calcule le temps actuel et met à jour les labels
void MainWindow::updateStatsUi(){
    qint64 currentMs = elapsedMs_;
    if(running_) currentMs +=simTimer_.elapsed();

    if(lblTime_) lblTime_->setText("Temps: " + formatMs(currentMs));
    if(lblPiece_) lblPiece_->setText(QString("Pièces: %1/%2").arg(piecescollecte_).arg(totalPieces_));
}

//Recupere le nom de la strategie selectionnee par l'utilisateur
void MainWindow::choixStrategy(){
    const QString choix = strategyCombo_->currentText();

    //Cree dynamiquement la bonne strategie
    if(choix == "Random"){
        strategy_ = std::make_unique<RandomStrategy>();
    }
    if(choix=="BFS"){
        strategy_ = std::make_unique<BFSStrategy>();
    }
    if(choix=="A*"){
        strategy_ = std::make_unique<AstarStrategy>();
    }
    if(choix=="Greedy"){
        strategy_ = std::make_unique<GreedyStrategy>();
    }
    //Utilisation de std::make_unique pour manipuler les strategies par polymorphisme
}
