#include "oduncalma.h"
#include "ui_oduncalma.h"
#include <QDate>
#include <QHeaderView>

OduncAlma::OduncAlma(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::OduncAlma)
{
    ui->setupUi(this);
    ui->de_oduncTarihi->setDate(QDate::currentDate());

    uyeModel = new QSqlQueryModel(this);
    kitapModel = new QSqlQueryModel(this);
    oduncModel = new QSqlQueryModel(this);
    sorgu = new QSqlQuery(db);

    listeleUye();
    listeleKitap();
    listeleOdunc();
}

OduncAlma::~OduncAlma()
{
    delete ui;
}

void OduncAlma::listeleUye()
{
    QSqlQuery q;
    q.exec("SELECT uye_no, uye_ad, uye_soyad FROM uye");
    uyeModel->setQuery(std::move(q));
    ui->tv_uyeler->setModel(uyeModel);
    ui->tv_uyeler->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void OduncAlma::listeleKitap()
{
    QSqlQuery q;
    q.exec("SELECT kitap_no, kitap_ad, kitap_sayisi FROM kitap");
    kitapModel->setQuery(std::move(q));
    ui->tv_kitaplar->setModel(kitapModel);
    ui->tv_kitaplar->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void OduncAlma::listeleOdunc()
{
    QSqlQuery q;
    q.exec("SELECT uye_no, kitap_no, odunc_alma_tarihi FROM odunc_alinan");
    oduncModel->setQuery(std::move(q));
    ui->tv_oduncListesi->setModel(oduncModel);
    ui->tv_oduncListesi->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void OduncAlma::on_tv_uyeler_clicked(const QModelIndex &index)
{
    ui->le_uyeNo->setText(uyeModel->data(uyeModel->index(index.row(), 0)).toString());
}

void OduncAlma::on_tv_kitaplar_clicked(const QModelIndex &index)
{
    ui->le_kitapNo->setText(kitapModel->data(kitapModel->index(index.row(), 0)).toString());
}

void OduncAlma::on_btn_oduncAl_clicked()
{
    QString uyeNo = ui->le_uyeNo->text();
    QString kitapNo = ui->le_kitapNo->text();
    QString oduncTarihi = ui->de_oduncTarihi->date().toString("dd/MM/yyyy");

    if (uyeNo.isEmpty() || kitapNo.isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen tablolardan üye ve kitap seçiniz!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("SELECT count(*) FROM odunc_alinan WHERE uye_no = :uyeNo AND kitap_no = :kitapNo");
    sorgu->bindValue(":uyeNo", uyeNo);
    sorgu->bindValue(":kitapNo", kitapNo);
    sorgu->exec();
    if (sorgu->next() && sorgu->value(0).toInt() > 0) {
        QMessageBox::information(this, "Hata!", "Bu üye bu kitabı şu an ödünç almış tekrar ödünç verilemez!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("SELECT kitap_sayisi FROM kitap WHERE kitap_no = :kitapNo");
    sorgu->bindValue(":kitapNo", kitapNo);
    sorgu->exec();

    int toplamStok = 0;
    if (sorgu->next()) {
        toplamStok = sorgu->value(0).toInt();
    }

    if (toplamStok <= 0) {
        QMessageBox::critical(this, "Hata!", "Bu kitabın stoğu tükenmiştir!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("INSERT INTO odunc_alinan (uye_no, kitap_no, odunc_alma_tarihi) VALUES (:uyeNo, :kitapNo, :tarih)");
    sorgu->bindValue(":uyeNo", uyeNo);
    sorgu->bindValue(":kitapNo", kitapNo);
    sorgu->bindValue(":tarih", oduncTarihi);

    if (sorgu->exec()) {
        sorgu->clear();
        sorgu->prepare("UPDATE kitap SET kitap_sayisi = :stok WHERE kitap_no = :kitapNo");
        sorgu->bindValue(":stok", toplamStok - 1);
        sorgu->bindValue(":kitapNo", kitapNo);
        sorgu->exec();

        listeleOdunc();
        listeleKitap();
        ui->le_uyeNo->clear();
        ui->le_kitapNo->clear();
        ui->de_oduncTarihi->setDate(QDate::currentDate());
    } else {
        QMessageBox::critical(this, "Hata!", "Ödünç alma işlemi gerçekleştirilemedi!");
    }
}
