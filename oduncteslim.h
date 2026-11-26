#ifndef ODUNCTESLIM_H
#define ODUNCTESLIM_H

#include <QDialog>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QModelIndex>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlQueryModel>


namespace Ui {
class OduncTeslim;
}

class OduncTeslim : public QDialog
{
    Q_OBJECT

public:
    explicit OduncTeslim(QSqlDatabase,QWidget *parent = nullptr);
    ~OduncTeslim();

private slots:
    void on_tv_oduncListesi_clicked(const QModelIndex &index);

    void on_tv_teslimEdilenler_clicked(const QModelIndex &index);

    void on_btn_teslimEt_clicked();

private:
    Ui::OduncTeslim *ui;
    QSqlQueryModel *oduncModel;
    QSqlQuery *sorgu;
    void listeleOdunc();
    QSqlQueryModel *teslimModel;
    QString secilenOduncTarihi;
    void listeleTeslimEdilenler();

};

#endif // ODUNCTESLIM_H
