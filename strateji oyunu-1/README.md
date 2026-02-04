# Karşılıklı Strateji Oyunu (C)

Bu proje, kendi geliştirdiğim, iki oyuncunun aynı cihaz üzerinden karşılıklı oynayabildiği bir strateji masa oyunudur.

## 🎮 Oyunun Amacı ve Mantığı
Oyun, 9x9 boyutunda toplam 81 kareden oluşan bir tahta üzerinde oynanır. Temel amaç, oyuncuların kendi piyonlarını stratejik bir şekilde hareket ettirerek rakip oyuncunun piyonlarını ele geçirmesidir.

### 📜 Oyun Kuralları
1. **Başlangıç:** Oyuna başlarken 1. Oyuncuya ait 8 adet '1' piyonu ve 2. Oyuncuya ait 8 adet '2' piyonu tahtaya rastgele yerleştirilir.
2. **Normal Hareket:** Piyonlar sadece **sağa, sola ve çapraz** yönlere (toplam 6 farklı hareket) doğru **1 birim** ilerleyebilir.
3. **Yasaklı Hareketler:** Piyonlar kesinlikle düz ileri veya düz geri hareket edemezler.
4. **Taş Yeme (Ele Geçirme):** Bir oyuncu, rakip piyonu yemek için **çapraz yönde 2 birim** hareket ederek rakip piyonun üzerinden atlar ve piyonu ele geçirir.
5. **Hamle İptali:** Oyuncu, bir taş seçtikten sonra hamle yapmaktan vazgeçerse **'0' (sıfır)** girerek taş seçimi ekranına geri dönebilir ve farklı bir taş seçebilir.
6. **Hata Yönetimi:** Geçersiz bir koordinat seçildiğinde veya kural dışı bir hamle yapılmaya çalışıldığında sistem uyarı mesajı verir.

## 🛠️ Teknik Detaylar
* **Programlama Dili:** C.
* **Geliştirici:** [idris özbağçe] - Konya Teknik Üniversitesi.
* **Arayüz:** Konsol (Terminal) tabanlı kullanıcı arayüzü.
* **Koordinat Sistemi:** Matris yapısı üzerinde A1, B2 gibi harf-sayı kombinasyonları kullanılır.

## 🚀 Nasıl Oynanır?
1. Uygulamayı çalıştırdığınızda 9x9'luk tahta ve piyonların konumları ekrana gelir.
2. Sırası gelen oyuncu, hareket ettirmek istediği kendi piyonunun koordinatını (Örn: A1) girer.
3. Hedef koordinat istendiğinde, oyuncu fikrini değiştirirse **0** girerek başına dönebilir veya gitmek istediği hedef koordinatı (Örn: B2) girerek hamlesini tamamlar.
