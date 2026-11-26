#ifndef ODUNCALMA_H
#define ODUNCALMA_H

#include <QDialog>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QMessageBox>


namespace Ui {
class OduncAlma;
}

class OduncAlma : public QDialog
{
    Q_OBJECT

public:
    explicit OduncAlma(QSqlDatabase ,QWidget *parent = nullptr);
    ~OduncAlma();

private slots:
    void on_tv_uyeler_clicked(const QModelIndex &index);

    void on_tv_kitaplar_clicked(const QModelIndex &index);

    void on_btn_oduncAl_clicked();

private:
    Ui::OduncAlma *ui;
    QSqlQueryModel *uyeModel;
    QSqlQueryModel *kitapModel;
    QSqlQueryModel *oduncModel;
    QSqlQuery *sorgu;

    void listeleUye();
    void listeleKitap();
    void listeleOdunc();
};

#endif // ODUNCALMA_H
