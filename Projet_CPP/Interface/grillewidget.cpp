#include "grillewidget.h"
#include <QPainter>
#include <QPen>

Grillewidget::Grillewidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(400,400);
}

void Grillewidget::setModel(const Grille* grille, const Agent* agent) {
    grille_ = grille;
    agent_ = agent;
    update();
}

void Grillewidget::setCaseTaille(int px) {
    caseTaille_ = px;
    update();
}

void Grillewidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if(!grille_) {
        painter.drawText(rect(), Qt::AlignCenter, "Aucun modèle chargé");
        return;
    }

    const int w = grille_->getLongueur();
    const int h = grille_->getLargeur();

    const int grillepxW = w* caseTaille_;
    const int grillepxH = h* caseTaille_;

    const int offsetX = (width() - grillepxW) /2;
    const int offsetY = (height() - grillepxH) /2;

    for(int y=0; y<h; y++){
        for(int x=0; x<w; x++){
            QRect cellRect(offsetX + x*caseTaille_, offsetY + y*caseTaille_, caseTaille_, caseTaille_);

            Position p{x,y};
            const Case& c =grille_->getCase(p);

            switch (c.getType()) {
            case Typecase::Obstacle:
                painter.fillRect(cellRect, Qt::darkGray);
                break;
            case Typecase::Arrivee:
                painter.fillRect(cellRect, Qt::green);
                break;
            case Typecase::Piece:
                painter.fillRect(cellRect, c.isDecouverte() ? Qt::white : QColor(220,220,220));
                painter.save();
                painter.setPen(Qt::NoPen);
                painter.setBrush(QColor(255,255,0,90));
                painter.drawEllipse(cellRect.adjusted(2,2,-2,-2));

                painter.setBrush(QColor(255,215,0,220));
                painter.drawEllipse(cellRect.adjusted(caseTaille_/3,caseTaille_/3,-caseTaille_/3,-caseTaille_/3));

                painter.restore();
                break;
            case Typecase::Depart:
                painter.fillRect(cellRect, Qt::cyan);
                break;
            case Typecase::Vide:
            default:
                painter.fillRect(cellRect, c.isDecouverte() ? Qt::white : QColor(220,220,220));
                break;
            }


            painter.setPen(QPen(Qt::black));
            painter.drawRect(cellRect);
        }

    }

    if (agent_) {
        Position ap = agent_->getPosition();

        QRect agentRect(offsetX + ap.x*caseTaille_, offsetY + ap.y*caseTaille_, caseTaille_, caseTaille_);
        painter.setBrush(Qt::red);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(agentRect.adjusted(4,4,-4,-4));
    }
}
