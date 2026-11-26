#include "kitapislemleri.h"
#include "ui_kitapislemleri.h"
#include <QHeaderView>

KitapIslemleri::KitapIslemleri(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::KitapIslemleri)
{
    ui->setupUi(this);
    model = new QSqlTableModel(this, db);
    sorgu = new QSqlQuery(db);
    model->setTable("kitap");
    model->select();

    ui->tv_kitaplar->setModel(model);
    ui->tv_kitaplar->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tv_suankiOdunc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tv_gecmisOdunc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

KitapIslemleri::~KitapIslemleri()
{
    delete ui;
}

void KitapIslemleri::on_tv_kitaplar_clicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    int satir = index.row();
    QString kitapNo = model->data(model->index(satir, 0)).toString();
    ui->le_kitapNo->setText(kitapNo);
    ui->le_kitapAd->setText(model->data(model->index(satir, 1)).toString());
    ui->le_kitapStok->setText(model->data(model->index(satir, 2)).toString());

    QSqlQueryModel *suankiModel = new QSqlQueryModel(this);
    QSqlQuery suankiSorgu(model->database());
    suankiSorgu.prepare("SELECT uye_no, kitap_no, odunc_alma_tarihi FROM odunc_alinan WHERE kitap_no = :no");
    suankiSorgu.bindValue(":no", kitapNo);
    suankiSorgu.exec();
    suankiModel->setQuery(std::move(suankiSorgu));
    ui->tv_suankiOdunc->setModel(suankiModel);
    ui->tv_suankiOdunc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSqlQueryModel *gecmisModel = new QSqlQueryModel(this);
    QSqlQuery gecmisSorgu(model->database());
    gecmisSorgu.prepare("SELECT uye_no, kitap_no, alma_tarihi, verme_tarihi FROM odunc_teslim_edilen WHERE kitap_no = :no");
    gecmisSorgu.bindValue(":no", kitapNo);
    gecmisSorgu.exec();
    gecmisModel->setQuery(std::move(gecmisSorgu));
    ui->tv_gecmisOdunc->setModel(gecmisModel);
    ui->tv_gecmisOdunc->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void KitapIslemleri::on_btn_yeniKayit_clicked()
{
    if (ui->le_kitapAd->text().isEmpty() || ui->le_kitapStok->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Gerekli alanları doldurunuz!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("INSERT INTO kitap (kitap_ad, kitap_sayisi) VALUES (:ad, :sayi)");
    sorgu->bindValue(":ad", ui->le_kitapAd->text());
    sorgu->bindValue(":sayi", ui->le_kitapStok->text());

    if (sorgu->exec()) {
        model->select();
        ui->le_kitapAd->clear();
        ui->le_kitapStok->clear();
    } else {
        QMessageBox::critical(this, "Hata!", "Kitap eklenemedi!");
    }
}

void KitapIslemleri::on_btn_guncelle_clicked()
{
    if (ui->le_kitapAd->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen tablodan güncellenecek bir kitap seçin!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("UPDATE kitap SET kitap_ad = :ad, kitap_sayisi = :sayi WHERE kitap_no = :no");
    sorgu->bindValue(":ad", ui->le_kitapAd->text());
    sorgu->bindValue(":sayi", ui->le_kitapStok->text());
    sorgu->bindValue(":no", ui->le_kitapNo->text());

    if (sorgu->exec()) {
        model->select();
        ui->le_kitapNo->clear();
        ui->le_kitapAd->clear();
        ui->le_kitapStok->clear();
    } else {
        QMessageBox::critical(this, "Hata!", "Güncelleme işlemi başarısız!");
    }
}

void KitapIslemleri::on_btn_sil_clicked()
{
    int satir = ui->tv_kitaplar->currentIndex().row();
    QString kitapNo = model->data(model->index(satir, 0)).toString();

    if (ui->le_kitapAd->text().isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen tablodan silinecek bir kitap seçin!");
        return;
    }

    sorgu->clear();
    sorgu->prepare("SELECT * FROM odunc_alinan WHERE kitap_no = :no");
    sorgu->bindValue(":no", kitapNo);
    sorgu->exec();

    int sayac = 0;
    while (sorgu->next()) {
        sayac++;
    }

    if (sayac > 0) {
        QMessageBox::critical(this, "Hata", "Bu kitap silinemez. Bu kitap bir üyeye ödünç verilmiştir.");
        return;
    } else {
        sorgu->clear();
        sorgu->prepare("DELETE FROM kitap WHERE kitap_no = :no");
        sorgu->bindValue(":no", kitapNo);

        if (!sorgu->exec()) {
            QMessageBox::critical(this, "Hata", "Kitap silinemedi!");
            return;
        }

        model->select();

        ui->le_kitapNo->clear();
        ui->le_kitapAd->clear();
        ui->le_kitapStok->clear();
    }
}
