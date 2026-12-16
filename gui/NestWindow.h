#pragma once
#include <QWidget>
#include "NestPresenter.h"
#include "NestRegistry.h"

class QLineEdit;
class QPushButton;
class QListWidget;
class QLabel;

class NestWindow : public QWidget, public NestPresenter {
    Q_OBJECT
    NestRegistry registry_;
    QLineEdit* locationEdit_;
    QLineEdit* eggsEdit_;
    QPushButton* addButton_;
    QListWidget* list_;
    QLabel* status_;

public:
    explicit NestWindow(QWidget* parent = nullptr);

    void present(const std::string& line) override;

private slots:
    void onAddClicked();
};