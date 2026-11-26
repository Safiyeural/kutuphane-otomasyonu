#ifndef KITAPISLEMLERI_H
#define KITAPISLEMLERI_H

#include <QDialog>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlTableModel>

namespace Ui {
class KitapIslemleri;
}

class KitapIslemleri : public QDialog
{
    Q_OBJECT

public:
    explicit KitapIslemleri(QSqlDatabase,QWidget *parent = nullptr);
    ~KitapIslemleri();

private slots:
    void on_tv_kitaplar_clicked(const QModelIndex &index);

    void on_btn_yeniKayit_clicked();

    void on_btn_guncelle_clicked();

    void on_btn_sil_clicked();

private:
    Ui::KitapIslemleri *ui;
    QSqlTableModel *model;
    QSqlQuery *sorgu;
    QSqlQueryModel *suankiModel;
    QSqlQueryModel *gecmisModel;

};

#endif // KITAPISLEMLERI_H
