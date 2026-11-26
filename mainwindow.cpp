#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "uyeislemleri.h"
#include "kitapislemleri.h"
#include "oduncalma.h"
#include "oduncteslim.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSqlError>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QDir dizin(QCoreApplication::applicationDirPath());
    QString dbYolu;

    for (int i = 0; i < 6; ++i) {
        QFileInfo fi1(dizin.filePath("kutuphane.db"));
        if (fi1.exists() && fi1.size() > 0) {
            dbYolu = fi1.absoluteFilePath();
            break;
        }
        QFileInfo fi2(dizin.filePath("Odev2/kutuphane.db"));
        if (fi2.exists() && fi2.size() > 0) {
            dbYolu = fi2.absoluteFilePath();
            break;
        }
        if (!dizin.cdUp()) {
            break;
        }
    }

    if (dbYolu.isEmpty()) {
        dbYolu = QCoreApplication::applicationDirPath() + "/kutuphane.db";
    }

    db.setDatabaseName(dbYolu);

    if (!db.open()) {
        ui->statusbar->showMessage("Veri tabanına bağlanılamadı: " + db.lastError().text());
    } else {
        QSqlQuery tabloSorgu(db);
        tabloSorgu.exec("CREATE TABLE IF NOT EXISTS uye ("
                        "uye_no INTEGER PRIMARY KEY AUTOINCREMENT, "
                        "uye_ad TEXT, "
                        "uye_soyad TEXT)");
        tabloSorgu.exec("CREATE TABLE IF NOT EXISTS kitap ("
                        "kitap_no INTEGER PRIMARY KEY AUTOINCREMENT, "
                        "kitap_ad TEXT, "
                        "kitap_sayisi INTEGER)");
        tabloSorgu.exec("CREATE TABLE IF NOT EXISTS odunc_alinan ("
                        "uye_no INTEGER, "
                        "kitap_no INTEGER, "
                        "odunc_alma_tarihi TEXT, "
                        "PRIMARY KEY(uye_no, kitap_no))");
        tabloSorgu.exec("CREATE TABLE IF NOT EXISTS odunc_teslim_edilen ("
                        "uye_no INTEGER, "
                        "kitap_no INTEGER, "
                        "alma_tarihi TEXT, "
                        "verme_tarihi TEXT, "
                        "borc INTEGER, "
                        "PRIMARY KEY(uye_no, kitap_no))");

        ui->statusbar->showMessage("Veri tabanına bağlanıldı");
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_uyeIslemleri_clicked()
{
    UyeIslemleri *uyeEkran = new UyeIslemleri(db, this);
    uyeEkran->show();
}

void MainWindow::on_btn_kitapIslemleri_clicked()
{
    KitapIslemleri *kitapEkran = new KitapIslemleri(db, this);
    kitapEkran->show();
}

void MainWindow::on_btn_oduncAlma_clicked()
{
    OduncAlma *oduncEkran = new OduncAlma(db, this);
    oduncEkran->show();
}

void MainWindow::on_btn_oduncTeslim_clicked()
{
    OduncTeslim *teslimEkran = new OduncTeslim(db, this);
    teslimEkran->show();
}
