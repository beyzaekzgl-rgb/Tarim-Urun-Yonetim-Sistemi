# Tarım Ürün Yönetim Sistemi

Bu proje, bir çiftçi veya tarım kooperatifinin elindeki ürünleri dijital ortamda kolayca yönetebilmesi, listelemesi, silebilmesi ve arayabilmesi için geliştirilmiş temel bir yönetim sistemidir. 1. sınıf temel C++ ve veri yönetimi mantığını pekiştirmek amacıyla geliştirilmektedir.

---

## 🎯 Projenin Amacı
Geleneksel tarım yönetim yöntemlerini dijitalleştirerek ürün takibini kolaylaştırmak, RAM üzerinde dinamik veri yönetimini simüle etmek ve portföy odaklı bir yazılım mimarisi oluşturmak.

---

## 🛠️ Kullanılan Teknolojiler ve C++ Konuları
Projenin bu aşamasına kadar (V1 - V4) aşağıdaki temel programlama konseptleri aktif olarak kullanılmıştır:

* **Modüler Yapı:** Kodun okunabilirliğini artıran fonksiyonel tasarım (`void urunekle`, `void urunlistele` vb.).
* **Dinamik Veri Yapıları:** Eleman sayısı değiştikçe kendi kendini boyutlandıran C++ `vector` yapısı.
* **Nesne Şablonları:** Ürün adı, miktarı ve şehrini tek bir çatı altında toplayan `struct` mimarisi.
* **Kontrol Akışları:** Sonsuz menü döngüsü için `while` ve kullanıcı seçimleri için `switch-case` yapıları.
* **Algoritma ve Arama:** Metin karşılaştırma kütüphanesi (`<string.h>` / `strcmp`) kullanılarak yapılan doğrusal arama (Linear Search) algoritması.

---

## 🚀 Gelecekte Eklenecek Özellikler (Yol Haritası)
Proje şu an geliştirilme aşamasındadır. Yakında eklenecek özellikler:

* [ ] **V5 - V6:** Verilerin program kapansa bile silinmemesi için Dosya İşlemleri (`ifstream`/`ofstream`) entegrasyonu.
* [ ] **V7:** Toplam ürün sayısı, kg ve şehir analizlerini içeren İstatistik Paneli.
* [ ] **V8:** Güvenli giriş için Kullanıcı Yetkilendirme (Giriş Paneli).
* [ ] **Gelecek Vizyonu:** Aynı algoritmanın Python ile yeniden yazılarak veri analizi ve görselleştirme boyutuna taşınması.

---

## 💻 Kurulum ve Çalıştırma

Projeyi yerel bilgisayarınızda çalıştırmak için:

1. Depoyu klonlayın:
   ```bash
   git clone [https://github.com/beyzaekzgl-rgb/Tarim-Urun-Yonetim-Sistemi.git](https://github.com/beyzaekzgl-rgb/Tarim-Urun-Yonetim-Sistemi.git)
