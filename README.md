# Parking tizimi (C++ konsol dasturi)

Terminalda ishlaydigan parking boshqaruv tizimi. Grafik interfeys yoki veb-sahifa yo‘q:
barcha amallar raqamli menyular orqali bajariladi. Interfeys uch tilda ishlaydi:
**O‘zbekcha, Русский, English**.

## Loyiha tuzilmasi

```
ParkingSystem/
├── src/
│   ├── main.cpp          # Dastur boshlanishi: yuklash, admin hisobi, asosiy menyu
│   ├── menu.cpp          # Tarjimalar, kiritish/chiqarish yordamchilari, menyular va kabinetlar
│   ├── auth.cpp          # Ro‘yxatdan o‘tish, kirish, parolni tiklash, profil, foydalanuvchilar
│   ├── parking.cpp       # Parking joylari: ko‘rish, band qilish, bo‘shatish, admin boshqaruvi
│   ├── services.cpp      # Xizmatlar, reklamalar, aksiyalar va "Tizim haqida"
│   └── storage.cpp       # data/ fayllariga saqlash va ulardan o‘qish
├── include/
│   ├── menu.h
│   ├── auth.h
│   ├── parking.h
│   ├── services.h
│   └── storage.h
├── data/
│   ├── users.txt           # foydalanuvchilar (parollar xesh ko‘rinishida)
│   ├── parking_places.txt  # parking joylari va bandlik
│   ├── services.txt        # xizmatlar        (qo‘shimcha fayl)
│   ├── ads.txt             # reklamalar       (qo‘shimcha fayl)
│   ├── promotions.txt      # aksiyalar        (qo‘shimcha fayl)
│   └── settings.txt        # tanlangan til    (qo‘shimcha fayl)
└── README.md
```

## Kompilyatsiya va ishga tushirish (Windows, g++)

Talab: MinGW-w64 g++ (C++17 qo‘llab-quvvatlashi kerak).

```bat
cd ParkingSystem
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/menu.cpp src/auth.cpp src/parking.cpp src/services.cpp src/storage.cpp -o parking.exe
parking.exe
```

PowerShell’da ishga tushirish: `.\parking.exe`

> Dasturni **ParkingSystem papkasining ichidan** ishga tushiring: ma’lumotlar `data/`
> papkasidan o‘qiladi. Papka yoki fayllar bo‘lmasa, dastur ularni namunaviy ma’lumotlar
> bilan o‘zi yaratadi.

Linux/macOS: `g++ -std=c++17 -Iinclude src/*.cpp -o parking && ./parking`

Dastur konsolni UTF-8 rejimiga o‘tkazadi (`SetConsoleOutputCP(CP_UTF8)`). Kirill harflari
to‘g‘ri ko‘rinishi uchun Windows Terminal yoki yangi PowerShell oynasidan foydalanish tavsiya etiladi.

## Administrator hisobi

| Login   | Parol       |
|---------|-------------|
| `admin` | `Admin2026` |

- Admin hisobi dastur ishga tushganda avtomatik yaratiladi (agar tizimda administrator bo‘lmasa).
- Parollar faylda ochiq saqlanmaydi, faqat tuzli (salt) xesh saqlanadi.
- Ro‘yxatdan o‘tishda `admin`, `administrator`, `root`, `system`, `moderator` loginlarini olib bo‘lmaydi.
  Har bir yangi hisob faqat **oddiy foydalanuvchi** roli bilan yaratiladi.
- Administrator parolini “Parolni tiklash” bo‘limi orqali o‘zgartirib bo‘lmaydi.
- Haqiqiy foydalanishda parolni birinchi kirishdanoq o‘zgartiring: Admin kabinet → 2 → admin ID (1) → “Yangi parol o‘rnatish”.

> Xavfsizlik eslatmasi: bu o‘quv loyihasi. Xesh algoritmi (FNV-1a) sodda namuna;
> real tizimda bcrypt/Argon2 kabi kriptografik algoritmlardan foydalaning.

## Menyular

Har bir menyuda raqam kiritiladi; **0** har doim “Orqaga”, “Chiqish” yoki “Hisobdan chiqish”.
Ma’lumot kiritish jarayonida istalgan bosqichda **0** kiritsangiz, amal bekor qilinadi.

### Asosiy menyu
1. Tilni tanlash (O‘zbekcha / Русский / English, tanlov saqlanadi)
2. Kirish — login va parol tekshiriladi, rolga qarab tegishli kabinet ochiladi (3 ta urinish)
3. Ro‘yxatdan o‘tish — ism-familiya, telefon, email, login, parol (+ tasdiqlash)
4. Parolni tiklash — login, telefon va email mos kelsa, yangi parol o‘rnatiladi
5. Parking — joylar va holatini ko‘rish (band qilish uchun tizimga kirish kerak)
6. Xizmatlar
7. Reklamalar
8. Aksiyalar
9. Tizim haqida
0. Chiqish

### Personal kabinet (foydalanuvchi)
1. Shaxsiy ma’lumotlarim
2. Ism, telefon yoki emailni yangilash
3. Parking joylari va band qilish (faqat bo‘sh joy)
4. Mening band joylarim (vaqt, davomiylik, hozirgi summa)
5. Band joyni bo‘shatish (faqat o‘zi band qilgan joy, to‘lov summasi ko‘rsatiladi)
6. Xizmatlar
7. Aksiyalar
8. Parking qoidalari
0. Hisobdan chiqish

### Admin kabinet
1. Barcha foydalanuvchilar
2. Foydalanuvchini ko‘rish / tahrirlash (ism, telefon, email, yangi parol)
3. Parking joylarini boshqarish — ro‘yxat, qo‘shish, tahrirlash (manzil, narx, holat), o‘chirish
4. Bandlik holati — band joylar, kim band qilgan, vaqt, bandlik foizi
5. Xizmatlarni boshqarish — ro‘yxat, qo‘shish, tahrirlash, o‘chirish
6. Reklamalarni boshqarish
7. Aksiyalarni boshqarish
0. Hisobdan chiqish

## Qoidalar va xatolarni boshqarish

- Parking joyida: ID, manzil, narx (so‘m/soat), holat — `bo‘sh` yoki `band`.
- Band joyni qayta band qilib bo‘lmaydi; foydalanuvchi faqat o‘z joyini bo‘shata oladi.
- To‘lov har bir boshlangan soat uchun hisoblanadi (kamida 1 soat).
- Quyidagi xatolar tekshiriladi: noto‘g‘ri login/parol, takroriy yoki ajratilgan login,
  noto‘g‘ri telefon/email/parol formati, parollar mos kelmasligi, noto‘g‘ri menyu tanlovi,
  mavjud bo‘lmagan ID, band joyni band qilish, boshqa odamning joyini bo‘shatish.
- Admin kabinetiga faqat `admin` roli bilan kirish mumkin (kirishda ham, kabinet ichida ham tekshiriladi).

## Ma’lumotlarni saqlash

Har bir o‘zgarishdan keyin ma’lumotlar darhol `data/` ichidagi fayllarga yoziladi va keyingi
ishga tushishda qayta yuklanadi. Format: har bir qatorda bitta yozuv, maydonlar `|` bilan
ajratilgan, `#` bilan boshlangan qatorlar izoh. Kiritilgan matndagi `|` belgisi avtomatik `/` ga almashtiriladi.

Boshlang‘ich holatga qaytarish uchun `data/` ichidagi fayllarni o‘chiring — dastur ularni
namunaviy ma’lumotlar va admin hisobi bilan qayta yaratadi.
