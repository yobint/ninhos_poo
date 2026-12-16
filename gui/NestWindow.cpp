#include "NestWindow.h"
#include "NestException.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QMessageBox>
#include <stdexcept>

NestWindow::NestWindow(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    auto* row = new QHBoxLayout();
    locationEdit_ = new QLineEdit(this);
    locationEdit_->setPlaceholderText("Localizacao");
    eggsEdit_ = new QLineEdit(this);
    eggsEdit_->setPlaceholderText("Ovos");
    addButton_ = new QPushButton("Registrar", this);
    row->addWidget(locationEdit_);
    row->addWidget(eggsEdit_);
    row->addWidget(addButton_);
    layout->addLayout(row);

    list_ = new QListWidget(this);
    layout->addWidget(list_);

    status_ = new QLabel("Pronto.", this);
    layout->addWidget(status_);

    connect(addButton_, &QPushButton::clicked,
            this, &NestWindow::onAddClicked);
    connect(locationEdit_, &QLineEdit::returnPressed,
            this, &NestWindow::onAddClicked);
}

void NestWindow::present(const std::string& line) {
    status_->setText(QString::fromStdString(line));
}

void NestWindow::onAddClicked() {
    std::string loc = locationEdit_->text().toStdString();

    int eggs;
    try {
        eggs = std::stoi(eggsEdit_->text().toStdString());
    } catch (...) {
        eggs = -1;   // força InvalidNestException no construtor
    }

    try {
        auto result = registry_.registerNest("Caretta caretta", loc, eggs);

        if (std::holds_alternative<RefusalReason>(result)) {
            auto reason = std::get<RefusalReason>(result);
            std::string msg = toString(reason);
            present(msg);
            QMessageBox::warning(this, "Recusa",
                                 QString::fromStdString(msg));
            return;
        }

        list_->clear();
        for (const auto& n : registry_.repository().all())
            list_->addItem(QString::fromStdString(n.summary()));

        present("Registrado.");
        locationEdit_->clear();
        eggsEdit_->clear();
    } catch (const InvalidNestException& e) {
        QString msg = QString("Ovos invalidos: %1 (ovos=%2)")
                          .arg(QString::fromUtf8(e.what()))
                          .arg(e.badEggs());
        status_->setText(QString::fromUtf8(e.what()));
        QMessageBox::critical(this, "Erro", msg);
    } catch (const NestException& e) {
        status_->setText(QString::fromUtf8(e.what()));
        QMessageBox::critical(this, "Erro", QString::fromUtf8(e.what()));
    }
}