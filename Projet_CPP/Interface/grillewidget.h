#pragma once

#include <Qwidget>
#include "../classes_generales/grille.hpp"
#include "../classes_generales/agent.hpp"

class Grillewidget : public QWidget{
    Q_OBJECT

    public :
        explicit Grillewidget(QWidget* parent= nullptr);

        void setModel(const Grille* grille, const Agent* agent);
        void setCaseTaille(int px);

    protected :
        void paintEvent(QPaintEvent* event) override;

    private :
        const Grille* grille_ = nullptr;
        const Agent* agent_ = nullptr;
        int caseTaille_ = 24;

};
