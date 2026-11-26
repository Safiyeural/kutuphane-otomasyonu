#include "oduncteslim.h"
#include "ui_oduncteslim.h"
#include <QDate>
#include <QHeaderView>

OduncTeslim::OduncTeslim(QSqlDatabase db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::OduncTeslim)
{
    ui->setupUi(this);
    ui->de_teslimTarihi->setDate(QDate::currentDate());

    oduncModel = new QSqlQueryModel(this);
    sorgu = new QSqlQuery(db);
    listeleOdunc();
    teslimModel = new QSqlQueryModel(this);
    listeleTeslimEdilenler();
}

OduncTeslim::~OduncTeslim()
{
    delete ui;
}

void OduncTeslim::listeleOdunc()
{
    QSqlQuery q;
    if (!q.exec("SELECT uye_no, kitap_no, odunc_alma_tarihi FROM odunc_alinan")) {
        QMessageBox::critical(this, "Hata", "Ödünç listesi yüklenemedi!");
    }
    oduncModel->setQuery(std::move(q));
    ui->tv_oduncListesi->setModel(oduncModel);
    ui->tv_oduncListesi->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void OduncTeslim::listeleTeslimEdilenler()
{
    QSqlQuery q;
    q.exec("SELECT uye_no, kitap_no, alma_tarihi, verme_tarihi, borc FROM odunc_teslim_edilen");
    teslimModel->setQuery(std::move(q));
    ui->tv_teslimEdilenler->setModel(teslimModel);
    ui->tv_teslimEdilenler->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void OduncTeslim::on_tv_oduncListesi_clicked(const QModelIndex &index)
{
    ui->le_uyeNo->setText(oduncModel->data(oduncModel->index(index.row(), 0)).toString());
    ui->le_kitapNo->setText(oduncModel->data(oduncModel->index(index.row(), 1)).toString());
    secilenOduncTarihi = oduncModel->data(oduncModel->index(index.row(), 2)).toString();
}

void OduncTeslim::on_tv_teslimEdilenler_clicked(const QModelIndex &index)
{
    ui->le_uyeNo->setText(teslimModel->data(teslimModel->index(index.row(), 0)).toString());
    ui->le_kitapNo->setText(teslimModel->data(teslimModel->index(index.row(), 1)).toString());
}

void OduncTeslim::on_btn_teslimEt_clicked()
{
    QString uyeNo = ui->le_uyeNo->text();
    QString kitapNo = ui->le_kitapNo->text();
    QString teslimTarihi = ui->de_teslimTarihi->date().toString("dd/MM/yyyy");
    QString oduncAlmaTarihi = secilenOduncTarihi;

    if (uyeNo.isEmpty() || kitapNo.isEmpty()) {
        QMessageBox::critical(this, "Hata!", "Lütfen listeden teslim edilecek bir kayıt seçin!");
        return;
    }

    QDate almaDegeri = QDate::fromString(oduncAlmaTarihi, "dd/MM/yyyy");
    QDate teslimDegeri = ui->de_teslimTarihi->date();
    int gunFarki = almaDegeri.daysTo(teslimDegeri);

    int borc = 0;
    if (gunFarki > 15) {
        borc = (gunFarki - 15) * 4;
    }

    sorgu->clear();
    sorgu->prepare("DELETE FROM odunc_alinan WHERE uye_no = :uyeNo AND kitap_no = :kitapNo");
    sorgu->bindValue(":uyeNo", uyeNo);
    sorgu->bindValue(":kitapNo", kitapNo);

    if (sorgu->exec()) {
        sorgu->clear();
        sorgu->prepare("SELECT kitap_sayisi FROM kitap WHERE kitap_no = :kitapNo");
        sorgu->bindValue(":kitapNo", kitapNo);
        sorgu->exec();

        int mevcutStok = 0;
        if (sorgu->next()) {
            mevcutStok = sorgu->value(0).toInt();
        }

        sorgu->clear();
        sorgu->prepare("UPDATE kitap SET kitap_sayisi = :stok WHERE kitap_no = :kitapNo");
        sorgu->bindValue(":stok", mevcutStok + 1);
        sorgu->bindValue(":kitapNo", kitapNo);
        sorgu->exec();

        sorgu->clear();
        sorgu->prepare("INSERT INTO odunc_teslim_edilen (uye_no, kitap_no, alma_tarihi, verme_tarihi, borc) VALUES (:uyeNo, :kitapNo, :almaTarihi, :vermeTarihi, :borc)");
        sorgu->bindValue(":uyeNo", uyeNo);
        sorgu->bindValue(":kitapNo", kitapNo);
        sorgu->bindValue(":almaTarihi", oduncAlmaTarihi);
        sorgu->bindValue(":vermeTarihi", teslimTarihi);
        sorgu->bindValue(":borc", borc);
        sorgu->exec();

        listeleOdunc();
        listeleTeslimEdilenler();

        ui->le_uyeNo->clear();
        ui->le_kitapNo->clear();
        ui->de_teslimTarihi->setDate(QDate::currentDate());
    } else {
        QMessageBox::critical(this, "Hata!", "Teslim etme işlemi gerçekleştirilemedi!");
    }
}
