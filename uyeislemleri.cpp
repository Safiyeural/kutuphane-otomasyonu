#include "uyeislemleri.h"
#include "ui_uyeislemleri.h"
#include <QHeaderView>
#include <QSqlError>

UyeIslemleri::UyeIslemleri(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::UyeIslemleri)
{
    ui->setupUi(this);
    sorgu = new QSqlQuery(db);
    model = new QSqlTableModel(this, db);
    model->setTable("uye");
    model->select();
    ui->tv_uyeler->setModel(model);
    ui->tv_uyeler->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

UyeIslemleri::~UyeIslemleri()
{
    delete ui;
}

void UyeIslemleri::on_tv_uyeler_clicked(const QModelIndex &index)
{
    ui->le_uyeNo->setText((model->index(index.row(), 0)).data().toString());
    ui->le_uyeAd->setText(model->index(index.row(), 1).data().toString());
    ui->le_uyeSoyad->setText(model->index(index.row(), 2).data().toString());
}

void UyeIslemleri::on_btn_yeniKayit_clicked()
{
    if (ui->le_uyeAd->text().isEmpty() || ui->le_uyeSoyad->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Gerekli alanları doldurunuz!");
        return;
    }

    sorgu->clear();
    if (!sorgu->prepare("INSERT INTO uye (uye_ad, uye_soyad) VALUES (:ad, :soyad)")) {
        QMessageBox::critical(this, "Prepare Hatası!", sorgu->lastError().text());
        return;
    }
    sorgu->bindValue(":ad", ui->le_uyeAd->text());
    sorgu->bindValue(":soyad", ui->le_uyeSoyad->text());

    if (!sorgu->exec()) {
        QMessageBox::critical(this, "Exec Hatası!", sorgu->lastError().text());
        return;
    }

    model->select();

    ui->le_uyeNo->clear();
    ui->le_uyeAd->clear();
    ui->le_uyeSoyad->clear();
}

void UyeIslemleri::on_btn_guncelle_clicked()
{
    if (ui->le_uyeNo->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen tablodan güncellenecek bir üye seçin!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("UPDATE uye SET uye_ad = :ad, uye_soyad = :soyad WHERE uye_no = :no");
    sorgu->bindValue(":ad", ui->le_uyeAd->text());
    sorgu->bindValue(":soyad", ui->le_uyeSoyad->text());
    sorgu->bindValue(":no", ui->le_uyeNo->text());

    if (!sorgu->exec()) {
        QMessageBox::critical(this, "Hata!", "Güncelleme işlemi gerçekleştirilemedi!\n" + sorgu->lastError().text());
        return;
    }

    model->select();

    ui->le_uyeNo->clear();
    ui->le_uyeAd->clear();
    ui->le_uyeSoyad->clear();
}

void UyeIslemleri::on_btn_sil_clicked()
{
    if (ui->le_uyeNo->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen tablodan silinecek bir üye seçin!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("SELECT * FROM odunc_alinan WHERE uye_no = :no");
    sorgu->bindValue(":no", ui->le_uyeNo->text());
    sorgu->exec();

    int sayac = 0;
    while (sorgu->next()) {
        sayac++;
    }

    if (sayac > 0) {
        QMessageBox::critical(this, "Hata", "Bu üye silinemez. Üyenin henüz teslim etmediği kitaplar vardır.");
        return;
    } else {
        sorgu->clear();
        sorgu->prepare("DELETE FROM uye WHERE uye_no = :no");
        sorgu->bindValue(":no", ui->le_uyeNo->text());

        if (!sorgu->exec()) {
            QMessageBox::critical(this, "Hata", "Üye silinemedi!\n" + sorgu->lastError().text());
            return;
        }

        model->select();

        ui->le_uyeNo->clear();
        ui->le_uyeAd->clear();
        ui->le_uyeSoyad->clear();
    }
}
