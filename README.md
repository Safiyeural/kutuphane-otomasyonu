# Kütüphane Yönetim Sistemi (Qt C++ & SQLite)

C++ ve Qt Widgets kullanılarak geliştirilmiş, SQLite veritabanı destekli masaüstü kütüphane otomasyon uygulaması.

## Özellikler
- **Üye İşlemleri:** Yeni üye ekleme, üye bilgilerini güncelleme ve üye silme *(üzerinde teslim edilmemiş kitap bulunan üyelerin silinmesini engeller)*.
- **Kitap İşlemleri:** Kitap ekleme, silme, stok güncelleme; seçilen kitabın mevcut ve geçmiş ödünç hareketlerini görüntüleme.
- **Ödünç Alma:** Üye ve kitap seçimiyle ödünç kaydı oluşturma, stok kontrolü, aynı kitabın tekrar alınmasını önleme ve otomatik stok düşümü.
- **Ödünç Teslim:** Kitap iadesi alma, stok güncelleme ve 15 günü aşan teslimlerde günlük 4 TL gecikme cezası hesaplama.

## Teknolojiler
- **Dil:** C++17
- **Arayüz:** Qt 6 (Qt Widgets)
- **Veritabanı:** SQLite (`QtSql`)

## Kurulum ve Çalıştırma
1. Depoyu bilgisayarınıza klonlayın:
   ```bash
   git clone https://github.com/Safiyeural/kutuphane-otomasyonu.git
   ```
2. `Odev2.pro` dosyasını **Qt Creator** ile açın.
3. Uygun derleme kitini (MinGW 64-bit) seçip projeyi derleyin ve çalıştırın (`Ctrl + R`).
