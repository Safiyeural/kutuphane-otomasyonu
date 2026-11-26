#ifndef UYEISLEMLERI_H
#define UYEISLEMLERI_H

#include <QDialog>
#include <QSqlTableModel>
#include <QModelIndex>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlQueryModel>

namespace Ui {
class UyeIslemleri;
}

class UyeIslemleri : public QDialog
{
    Q_OBJECT

public:
    explicit UyeIslemleri(QSqlDatabase,QWidget *parent = nullptr);
    ~UyeIslemleri();

private slots:
    void on_tv_uyeler_clicked(const QModelIndex &index);

    void on_btn_yeniKayit_clicked();

    void on_btn_guncelle_clicked();

    void on_btn_sil_clicked();

private:
    Ui::UyeIslemleri *ui;
    QSqlTableModel *model;
    QSqlQuery *sorgu;

};

#endif // UYEISLEMLERI_H
