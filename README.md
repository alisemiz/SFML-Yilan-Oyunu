# 🐍 SFML Yılan Oyunu (C++) 🎮

Klasik Yılan (Snake) oyununun C++ ve SFML kütüphanesi kullanılarak geliştirilmiş modern bir versiyonudur. Bu proje, temel oyun mekaniklerini, SFML ile grafik ve ses yönetimini, basit dosya işlemlerini (rekor kaydı) ve C++ temellerini içerir.

---

## ✨ Öne Çıkan Özellikler

* **Klasik Oynanış:** Yemleri yiyerek büyüyen ve duvarlardan/kuyruktan kaçınmanız gereken akıcı yılan hareketi.
* **Dinamik Zorluk:** Yılan her 5 yem yediğinde oyun hızı artar.
* **Skor ve Rekor:** Mevcut skorunuzu takip eder ve en yüksek skorunuzu (`highscore.txt`) dosyasına kaydederek kalıcı hale getirir.
* **Görsel ve İşitsel Geri Bildirim:**
    * Yem yeme ve çarpma için ses efektleri.
    * Oyun boyunca çalan arka plan müziği.
    * Oyun Bitti ekranında skor ve yeniden başlatma bilgisi.
    * Yüksek skor kırıldığında özel bildirim.
* **Yeniden Başlatma:** Oyun Bitti ekranında 'R' tuşu ile hızlıca yeni bir oyuna başlama imkanı.
* **Çarpışma Önleme:** Yemin, yılanın gövdesi üzerinde oluşması engellenir.
* **Girdi Tamponlama:** Çok hızlı tuş basımlarında yılanın kendi içine dönerek ölmesi engellenir.

---

## 🛠️ Kullanılan Teknolojiler

* **Programlama Dili:** C++ (C++17 standartları hedeflenmiştir)
* **Grafik/Ses/Pencere Kütüphanesi:** [SFML (Simple and Fast Multimedia Library)](https://www.sfml-dev.org/) (Statik olarak derlenmiştir)
* **Derleyici:** MinGW-w64 (g++ 15.x veya uyumlu sürüm - MSYS2 üzerinden)
* **Ses Kütüphanesi Bağımlılığı:** OpenAL (MSYS2 üzerinden)
* **Geliştirme Ortamı (Önerilen):** Visual Studio Code (VS Code)

---

## 🚀 Kurulum ve Derleme

Bu proje, **MSYS2 MinGW-w64** ortamı için yapılandırılmıştır.

1.  **Gerekli Paketleri Kurun:**
    * Bilgisayarınızda [MSYS2](https://www.msys2.org/) kurulu değilse, kurun ve talimatlara göre güncelleyin (`pacman -Syu`).
    * **`MSYS2 MinGW 64-bit`** terminalini açın ve aşağıdaki paketleri kurun:
        ```bash
        # Gerekli derleyici araçları (zaten kurulu olabilir)
        pacman -S --needed base-devel mingw-w64-x86_64-toolchain

        # SFML kütüphanesi (Statik versiyonu)
        pacman -S mingw-w64-x86_64-sfml

        # SFML Ses modülünün bağımlılığı
        pacman -S mingw-w64-x86_64-openal
        ```

2.  **Projeyi Klonlayın:**
    * İstediğiniz bir klasöre gidin ve Git kullanarak bu depoyu klonlayın:
        ```bash
        git clone [https://github.com/KULLANICI_ADINIZ/SFML-Yilan-Oyunu.git](https://github.com/KULLANICI_ADINIZ/SFML-Yilan-Oyunu.git)
        cd SFML-Yilan-Oyunu
        ```
    * _(Yukarıdaki URL'yi kendi GitHub depo URL'niz ile değiştirmeyi unutmayın!)_

3.  **Gerekli Kaynak Dosyalarını Ekleyin:**
    * **Font:** Bir `arial.ttf` font dosyasını (genellikle `C:\Windows\Fonts` altında bulunur) projenin ana dizinine (`main.cpp`'nin yanına) kopyalayın.
    * **Sesler:** `eat.wav` (yem yeme), `crash.wav` (çarpma) ve `music.ogg` (arka plan müziği) dosyalarını internetteki ücretsiz kaynaklardan (örn: OpenGameArt, Freesound) bularak projenin ana dizinine kopyalayın.

4.  **Derleyin:**
    * **VS Code ile (Tavsiye Edilen):**
        * Projeyi VS Code ile açın (`code .` komutuyla veya `File > Open Folder`).
        * `Ctrl + Shift + B` tuşlarına basarak varsayılan derleme görevini (`SFML Build (Statik)`) çalıştırın.
    * **Manuel Olarak (Terminal):**
        * Proje ana dizininde bir **MinGW 64-bit** terminali açın.
        * Aşağıdaki `g++` komutunu çalıştırın:
            ```bash
            g++ -g main.cpp -o oyun.exe -DSFML_STATIC -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -lsfml-graphics-s -lsfml-window-s -lsfml-audio-s -lsfml-network-s -lsfml-system-s -lsfml-main -lopengl32 -lfreetype -lopenal -lvorbisenc -lvorbisfile -lvorbis -logg -lflac -lws2_32 -lgdi32 -lwinmm
            ```

5.  **Çalıştırın:**
    * Derleme başarılı olduktan sonra, proje ana dizininde oluşan `oyun.exe` dosyasına çift tıklayarak oyunu başlatabilirsiniz. (Statik derlendiği için ek DLL dosyalarına ihtiyaç duymaz).

---

## 🎮 Nasıl Oynanır?

* Yılanı hareket ettirmek için **W** (Yukarı), **A** (Sol), **S** (Aşağı), **D** (Sağ) tuşlarını kullanın.
* Yılan, siz bir yön tuşuna basana kadar hareket etmez.
* Amacınız, kırmızı yemleri yiyerek yılanı büyütmek ve en yüksek skoru elde etmektir.
* Ekranın kenarlarına veya yılanın kendi kuyruğuna çarparsanız oyun biter.
* Oyun bittiğinde, yeni bir oyuna başlamak için **'R'** tuşuna basın.

---

## 💡 Gelecekteki İyileştirmeler (Fikirler)

* [ ] Başlangıç menüsü ve duraklatma (Pause) özelliği.
* [ ] Farklı zorluk seviyeleri (başlangıç hızı ayarı).
* [ ] Yılan ve yem için daha güzel grafikler (Sprite kullanımı).
* [ ] Özel güçlendirmeler (örneğin yavaşlatma, ekstra puan).
* [ ] Kodu sınıflara ayırarak daha OOP (Nesne Yönelimli Programlama) bir yapı kurmak (`Game`, `Snake`, `Food` sınıfları).

---