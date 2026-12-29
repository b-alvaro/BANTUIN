#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
#include <climits>

using namespace std;

// 1. STRUCT DATA KAMPANYE
struct Kampanye {
    string id;
    string nama;
    string penggalang;
    string deskripsi;
    long long target;
    long long terkumpul;
    string status;
};

// 2. STRUCT DATA TRANSAKSI
struct Transaksi {
    string idTransaksi;
    string idKampanye;
    string namaDonatur;
    long long nominal;
};

// 3. STRUCT NODE LINKED LIST
struct NodeKampanye {
    Kampanye data;
    NodeKampanye *next;
};

NodeKampanye *head = NULL;

// 4. STRUCT QUEUE
const int MAX_QUEUE = 5;

struct Queue {
    string data[MAX_QUEUE];
    int front;
    int rear;
    int jumlah;
};

Queue antrean;

// 5. STRUCT STACK
struct NodeStack {
    Transaksi data;
    NodeStack *next;
};

NodeStack *topStack = NULL;
long long nomorTransaksi = 1;

// 6. FUNGSI INPUT
string inputTeks(string pesan) {
    string hasil;

    do {
        cout << pesan;
        getline(cin, hasil);

        if (hasil.empty()) {
            cout << "Input tidak boleh kosong!\n";
        }
    } while (hasil.empty());

    return hasil;
}

long long inputAngka(string pesan, long long minimum) {
    string input;
    long long angka;

    while (true) {
        cout << pesan;
        getline(cin, input);

        stringstream ss(input);
        char sisa;

        if ((ss >> angka) && !(ss >> sisa) && angka >= minimum) {
            return angka;
        }

        cout << "Input tidak valid! Minimal " << minimum << ".\n";
    }
}

int inputMenu() {
    return (int) inputAngka("Pilih menu: ", 0);
}

// 7. OPERASI LINKED LIST
NodeKampanye* cariNode(string id) {
    NodeKampanye *bantu = head;

    while (bantu != NULL) {
        if (bantu->data.id == id) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return NULL;
}

void tambahNodeAkhir(Kampanye data) {
    NodeKampanye *baru = new NodeKampanye;

    baru->data = data;
    baru->next = NULL;

    if (head == NULL) {
        head = baru;
    } else {
        NodeKampanye *bantu = head;

        while (bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = baru;
    }
}

void tampilkanKampanye() {
    cout << "\n========== DAFTAR KAMPANYE ==========\n";

    if (head == NULL) {
        cout << "Belum ada kampanye.\n";
        return;
    }

    NodeKampanye *bantu = head;
    int nomor = 1;

    while (bantu != NULL) {
        cout << "\nKampanye ke-" << nomor << endl;
        cout << "ID             : " << bantu->data.id << endl;
        cout << "Nama           : " << bantu->data.nama << endl;
        cout << "Penggalang     : " << bantu->data.penggalang << endl;
        cout << "Deskripsi      : " << bantu->data.deskripsi << endl;
        cout << "Target         : Rp" << bantu->data.target << endl;
        cout << "Terkumpul      : Rp" << bantu->data.terkumpul << endl;
        cout << "Status         : " << bantu->data.status << endl;

        bantu = bantu->next;
        nomor++;
    }
}

// 8. OPERASI QUEUE FIFO
void inisialisasiQueue() {
    antrean.front = 0;
    antrean.rear = -1;
    antrean.jumlah = 0;
}

bool queueKosong() {
    return antrean.jumlah == 0;
}

bool queuePenuh() {
    return antrean.jumlah == MAX_QUEUE;
}

bool enqueue(string id) {
    if (queuePenuh()) {
        cout << "Antrean verifikasi penuh!\n";
        return false;
    }

    antrean.rear = (antrean.rear + 1) % MAX_QUEUE;
    antrean.data[antrean.rear] = id;
    antrean.jumlah++;

    return true;
}

string dequeue() {
    if (queueKosong()) {
        return "";
    }

    string hasil = antrean.data[antrean.front];

    antrean.front = (antrean.front + 1) % MAX_QUEUE;
    antrean.jumlah--;

    return hasil;
}

void hapusDariQueue(string id) {
    Queue sementara;
    sementara.front = 0;
    sementara.rear = -1;
    sementara.jumlah = 0;

    while (!queueKosong()) {
        string nilai = dequeue();

        if (nilai != id) {
            sementara.rear =
                (sementara.rear + 1) % MAX_QUEUE;

            sementara.data[sementara.rear] = nilai;
            sementara.jumlah++;
        }
    }

    antrean = sementara;
}

void tampilkanQueue() {
    cout << "\n========== ANTREAN VERIFIKASI ==========\n";

    if (queueKosong()) {
        cout << "Antrean masih kosong.\n";
        return;
    }

    for (int i = 0; i < antrean.jumlah; i++) {
        int posisi = (antrean.front + i) % MAX_QUEUE;

        NodeKampanye *data = cariNode(antrean.data[posisi]);

        cout << i + 1 << ". ";

        if (data != NULL) {
            cout << data->data.id
                 << " - " << data->data.nama << endl;
        } else {
            cout << antrean.data[posisi] << endl;
        }
    }

    cout << "Kapasitas: " << antrean.jumlah
         << "/" << MAX_QUEUE << endl;
}

// 9. PENGAJUAN KAMPANYE
void ajukanKampanye() {
    cout << "\n========== AJUKAN KAMPANYE ==========\n";

    if (queuePenuh()) {
        cout << "Pengajuan ditolak. Antrean penuh!\n";
        return;
    }

    Kampanye data;

    data.id = inputTeks("ID Kampanye: ");

    if (cariNode(data.id) != NULL) {
        cout << "ID kampanye sudah digunakan!\n";
        return;
    }

    data.nama = inputTeks("Nama Kampanye: ");
    data.penggalang = inputTeks("Nama Penggalang: ");
    data.deskripsi = inputTeks("Deskripsi: ");
    data.target = inputAngka("Target Dana: Rp", 1);

    data.terkumpul = 0;
    data.status = "Menunggu";

    if (enqueue(data.id)) {
        tambahNodeAkhir(data);

        cout << "\nPengajuan kampanye berhasil!\n";
        cout << "Status: Menunggu verifikasi.\n";
        cout << "Posisi antrean: " << antrean.jumlah << endl;
    }
}

// 10. VERIFIKASI KAMPANYE
void verifikasiKampanye() {
    cout << "\n========== VERIFIKASI KAMPANYE ==========\n";

    if (queueKosong()) {
        cout << "Tidak ada pengajuan untuk diverifikasi.\n";
        return;
    }

    string id = antrean.data[antrean.front];

    NodeKampanye *data = cariNode(id);

    if (data == NULL) {
        dequeue();
        cout << "Data kampanye tidak ditemukan.\n";
        return;
    }

    cout << "ID Kampanye    : " << data->data.id << endl;
    cout << "Nama Kampanye  : " << data->data.nama << endl;
    cout << "Penggalang     : " << data->data.penggalang << endl;
    cout << "Target         : Rp" << data->data.target << endl;

    cout << "\n1. Setujui Kampanye\n";
    cout << "2. Tolak Kampanye\n";

    int pilihan = (int) inputAngka("Keputusan: ", 1);

    if (pilihan != 1 && pilihan != 2) {
        cout << "Pilihan tidak tersedia.\n";
        return;
    }

    dequeue();

    if (pilihan == 1) {
        data->data.status = "Disetujui";
        cout << "Kampanye berhasil disetujui!\n";
    } else {
        data->data.status = "Ditolak";
        cout << "Kampanye berhasil ditolak.\n";
    }
}

// 11. OPERASI STACK LIFO
void pushStack(Transaksi data) {
    NodeStack *baru = new NodeStack;

    baru->data = data;
    baru->next = topStack;

    topStack = baru;
}

bool stackKosong() {
    return topStack == NULL;
}

bool popStack(Transaksi &hasil) {
    if (stackKosong()) {
        return false;
    }

    NodeStack *hapus = topStack;

    hasil = hapus->data;

    topStack = topStack->next;

    delete hapus;

    return true;
}

// 12. FITUR DONASI
void donasiKampanye() {
    cout << "\n========== DONASI KAMPANYE ==========\n";

    if (head == NULL) {
        cout << "Belum ada kampanye.\n";
        return;
    }

    tampilkanKampanye();

    string id = inputTeks("\nMasukkan ID Kampanye: ");

    NodeKampanye *kampanye = cariNode(id);

    if (kampanye == NULL) {
        cout << "Kampanye tidak ditemukan!\n";
        return;
    }

    if (kampanye->data.status != "Disetujui") {
        cout << "Kampanye belum disetujui atau ditolak.\n";
        return;
    }

    string nama = inputTeks("Nama Donatur: ");
    long long nominal = inputAngka("Nominal Donasi (min Rp10000): Rp", 10000);

    if (nominal > LLONG_MAX - kampanye->data.terkumpul) {
        cout << "Nominal terlalu besar!\n";
        return;
    }

    Transaksi transaksi;

    transaksi.idTransaksi = "TRX" + to_string(nomorTransaksi);
    transaksi.idKampanye = id;
    transaksi.namaDonatur = nama;
    transaksi.nominal = nominal;

    kampanye->data.terkumpul += nominal;

    pushStack(transaksi);
    nomorTransaksi++;

    cout << "\nDonasi berhasil dicatat!\n";
    cout << "ID Transaksi : " << transaksi.idTransaksi << endl;
    cout << "Kampanye     : " << kampanye->data.nama << endl;
    cout << "Nominal      : Rp" << nominal << endl;
    cout << "Total Dana   : Rp" << kampanye->data.terkumpul << endl;
}

// 13. RIWAYAT TRANSAKSI
void tampilkanRiwayat() {
    cout << "\n========== RIWAYAT TRANSAKSI ==========\n";

    if (stackKosong()) {
        cout << "Belum ada transaksi donasi.\n";
        return;
    }

    NodeStack *bantu = topStack;
    int nomor = 1;

    while (bantu != NULL) {
        cout << "\nTransaksi ke-" << nomor << endl;
        cout << "ID Transaksi  : " << bantu->data.idTransaksi << endl;
        cout << "ID Kampanye   : " << bantu->data.idKampanye << endl;
        cout << "Nama Donatur  : " << bantu->data.namaDonatur << endl;
        cout << "Nominal       : Rp" << bantu->data.nominal << endl;

        bantu = bantu->next;
        nomor++;
    }

    cout << "\nUrutan ditampilkan dari transaksi terbaru.\n";
}

// 14. UNDO DONASI
void batalkanDonasi() {
    cout << "\n========== BATALKAN DONASI ==========\n";

    if (stackKosong()) {
        cout << "Tidak ada transaksi untuk dibatalkan.\n";
        return;
    }

    Transaksi terakhir = topStack->data;

    cout << "Transaksi terakhir:\n";
    cout << "ID        : " << terakhir.idTransaksi << endl;
    cout << "Donatur   : " << terakhir.namaDonatur << endl;
    cout << "Nominal   : Rp" << terakhir.nominal << endl;

    string konfirmasi = inputTeks("Batalkan transaksi? (Y/T): ");

    if (konfirmasi != "Y" && konfirmasi != "y") {
        cout << "Pembatalan dibatalkan oleh pengguna.\n";
        return;
    }

    Transaksi hasil;

    if (popStack(hasil)) {
        NodeKampanye *kampanye = cariNode(hasil.idKampanye);

        if (kampanye != NULL &&
            kampanye->data.terkumpul >= hasil.nominal) {

            kampanye->data.terkumpul -= hasil.nominal;

            cout << "Donasi berhasil dibatalkan!\n";
            cout << "Dana kampanye telah diperbarui.\n";

        } else {
            // Mengembalikan transaksi ke Stack
            pushStack(hasil);
            cout << "Pembatalan gagal. Data kampanye bermasalah.\n";
        }
    }
}

// 15. SEQUENTIAL SEARCH
void cariKampanye() {
    cout << "\n========== PENCARIAN KAMPANYE ==========\n";

    if (head == NULL) {
        cout << "Data kampanye kosong.\n";
        return;
    }

    string id = inputTeks("Masukkan ID yang dicari: ");

    NodeKampanye *bantu = head;
    int posisi = 1;

    while (bantu != NULL) {
        if (bantu->data.id == id) {
            cout << "\nKampanye ditemukan!\n";
            cout << "Posisi         : " << posisi << endl;
            cout << "ID             : " << bantu->data.id << endl;
            cout << "Nama           : " << bantu->data.nama << endl;
            cout << "Penggalang     : " << bantu->data.penggalang << endl;
            cout << "Deskripsi      : " << bantu->data.deskripsi << endl;
            cout << "Target         : Rp" << bantu->data.target << endl;
            cout << "Terkumpul      : Rp" << bantu->data.terkumpul << endl;
            cout << "Status         : " << bantu->data.status << endl;
            return;
        }

        bantu = bantu->next;
        posisi++;
    }

    cout << "Kampanye tidak ditemukan!\n";
}

// 16. BUBBLE SORT
void sortingKampanye() {
    cout << "\n========== SORTING KAMPANYE ==========\n";

    if (head == NULL) {
        cout << "Data kampanye kosong.\n";
        return;
    }

    bool tukar;

    do {
        tukar = false;

        NodeKampanye *bantu = head;

        while (bantu->next != NULL) {

            if (bantu->data.terkumpul <
                bantu->next->data.terkumpul) {

                Kampanye sementara = bantu->data;

                bantu->data = bantu->next->data;
                bantu->next->data = sementara;

                tukar = true;
            }

            bantu = bantu->next;
        }

    } while (tukar);

    cout << "Pengurutan berhasil!\n";
    cout << "Urutan: Dana terkumpul terbesar ke terkecil.\n";

    tampilkanKampanye();
}

// 17. DELETE NODE KAMPANYE
void hapusKampanye() {
    cout << "\n========== HAPUS KAMPANYE ==========\n";

    if (head == NULL) {
        cout << "Data kampanye kosong.\n";
        return;
    }

    string id = inputTeks("Masukkan ID Kampanye: ");

    NodeKampanye *bantu = head;
    NodeKampanye *sebelumnya = NULL;

    while (bantu != NULL && bantu->data.id != id) {
        sebelumnya = bantu;
        bantu = bantu->next;
    }

    if (bantu == NULL) {
        cout << "Kampanye tidak ditemukan!\n";
        return;
    }

    if (bantu->data.terkumpul > 0) {
        cout << "Kampanye tidak dapat dihapus karena sudah memiliki donasi.\n";
        return;
    }

    // Jika node pertama
    if (sebelumnya == NULL) {
        head = bantu->next;
    } else {
        sebelumnya->next = bantu->next;
    }

    // Jika masih berada di antrean, keluarkan juga
    if (bantu->data.status == "Menunggu") {
        hapusDariQueue(id);
    }

    delete bantu;

    cout << "Kampanye berhasil dihapus!\n";
}

// 18. PENYIMPANAN DATA KAMPANYE
void simpanKampanye() {
    ofstream file("kampanye.txt");

    if (!file.is_open()) {
        cout << "Gagal menyimpan data kampanye!\n";
        return;
    }

    NodeKampanye *bantu = head;

    while (bantu != NULL) {
        file << bantu->data.id << '\n';
        file << bantu->data.nama << '\n';
        file << bantu->data.penggalang << '\n';
        file << bantu->data.deskripsi << '\n';
        file << bantu->data.target << '\n';
        file << bantu->data.terkumpul << '\n';
        file << bantu->data.status << '\n';

        bantu = bantu->next;
    }

    file.close();
}

// 19. MEMUAT DATA KAMPANYE
void muatKampanye() {
    ifstream file("kampanye.txt");

    if (!file.is_open()) {
        return;
    }

    Kampanye data;
    string angka;

    while (getline(file, data.id)) {
        if (!getline(file, data.nama)) break;
        if (!getline(file, data.penggalang)) break;
        if (!getline(file, data.deskripsi)) break;
        if (!getline(file, angka)) break;

        stringstream ssTarget(angka);

        if (!(ssTarget >> data.target) || data.target <= 0) break;

        if (!getline(file, angka)) break;

        stringstream ssTerkumpul(angka);

        if (!(ssTerkumpul >> data.terkumpul) ||
            data.terkumpul < 0) break;

        if (!getline(file, data.status)) break;

        if (cariNode(data.id) != NULL) continue;

        tambahNodeAkhir(data);
    }

    file.close();
}

// 20. PENYIMPANAN QUEUE
void simpanQueue() {
    ofstream file("antrean.txt");

    if (!file.is_open()) {
        cout << "Gagal menyimpan antrean!\n";
        return;
    }

    for (int i = 0; i < antrean.jumlah; i++) {
        int posisi = (antrean.front + i) % MAX_QUEUE;
        file << antrean.data[posisi] << '\n';
    }

    file.close();
}

void muatQueue() {
    ifstream file("antrean.txt");

    if (!file.is_open()) {
        return;
    }

    string id;

    while (getline(file, id)) {
        NodeKampanye *data = cariNode(id);

        if (data != NULL && data->data.status == "Menunggu") {
            if (!enqueue(id)) {
                break;
            }
        }
    }

    file.close();
}


// 21. PENYIMPANAN STACK
// Simpan dari node terbawah menuju node teratas.
// Dengan demikian, urutan Stack tetap benar saat dimuat.
void simpanStackDariBawah(NodeStack *node, ofstream &file) {
    if (node == NULL) {
        return;
    }

    simpanStackDariBawah(node->next, file);

    file << node->data.idTransaksi << '\n';
    file << node->data.idKampanye << '\n';
    file << node->data.namaDonatur << '\n';
    file << node->data.nominal << '\n';
}

void simpanStack() {
    ofstream file("donasi.txt");

    if (!file.is_open()) {
        cout << "Gagal menyimpan transaksi!\n";
        return;
    }

    simpanStackDariBawah(topStack, file);

    file.close();
}

void muatStack() {
    ifstream file("donasi.txt");

    if (!file.is_open()) {
        return;
    }

    Transaksi data;
    string angka;

    while (getline(file, data.idTransaksi)) {
        if (!getline(file, data.idKampanye)) break;
        if (!getline(file, data.namaDonatur)) break;
        if (!getline(file, angka)) break;

        stringstream ss(angka);

        if (!(ss >> data.nominal) || data.nominal < 10000) {
            break;
        }

        if (cariNode(data.idKampanye) != NULL) {
            pushStack(data);
        }
    }

    file.close();
}

// 22. PENYIMPANAN NOMOR TRANSAKSI
void simpanNomorTransaksi() {
    ofstream file("nomor_transaksi.txt");

    if (file.is_open()) {
        file << nomorTransaksi;
        file.close();
    }
}

void muatNomorTransaksi() {
    ifstream file("nomor_transaksi.txt");

    if (file.is_open()) {
        long long angka;

        if (file >> angka && angka > 0) {
            nomorTransaksi = angka;
        }

        file.close();
    }
}

// 23. SIMPAN SELURUH DATA
void simpanSemuaData() {
    simpanKampanye();
    simpanQueue();
    simpanStack();
    simpanNomorTransaksi();
}
// DATA DUMMY UNTUK PENGUJIAN
void isiDataDummy() {

    // 1. Kampanye disetujui
    Kampanye k1;
    k1.id = "KMP001";
    k1.nama = "Bantuan Pendidikan Anak Yatim";
    k1.penggalang = "Yayasan Peduli Sesama";
    k1.deskripsi = "Penggalangan dana pendidikan anak yatim.";
    k1.target = 5000000;
    k1.terkumpul = 1500000;
    k1.status = "Disetujui";
    tambahNodeAkhir(k1);

    Kampanye k2;
    k2.id = "KMP002";
    k2.nama = "Renovasi Mushola Al-Ikhlas";
    k2.penggalang = "Remaja Masjid Al-Ikhlas";
    k2.deskripsi = "Dana renovasi dan perbaikan mushola.";
    k2.target = 10000000;
    k2.terkumpul = 2000000;
    k2.status = "Disetujui";
    tambahNodeAkhir(k2);

    Kampanye k3;
    k3.id = "KMP003";
    k3.nama = "Bantuan Korban Bencana";
    k3.penggalang = "Komunitas Peduli Bencana";
    k3.deskripsi = "Bantuan kebutuhan pokok korban bencana.";
    k3.target = 8000000;
    k3.terkumpul = 750000;
    k3.status = "Disetujui";
    tambahNodeAkhir(k3);

    // 2. Kampanye menunggu verifikasi
    Kampanye k4;
    k4.id = "KMP004";
    k4.nama = "Pengadaan Al-Qur'an untuk Santri";
    k4.penggalang = "Rumah Tahfizh";
    k4.deskripsi = "Pengadaan Al-Qur'an untuk kegiatan belajar.";
    k4.target = 3000000;
    k4.terkumpul = 0;
    k4.status = "Menunggu";
    tambahNodeAkhir(k4);
    enqueue(k4.id);

    Kampanye k5;
    k5.id = "KMP005";
    k5.nama = "Bantuan Pangan Panti Asuhan";
    k5.penggalang = "Komunitas Berbagi";
    k5.deskripsi = "Bantuan bahan pangan untuk panti asuhan.";
    k5.target = 4000000;
    k5.terkumpul = 0;
    k5.status = "Menunggu";
    tambahNodeAkhir(k5);
    enqueue(k5.id);

    // 3. Kampanye ditolak
    Kampanye k6;
    k6.id = "KMP006";
    k6.nama = "Bantuan Pengobatan Dhuafa";
    k6.penggalang = "Relawan Kemanusiaan";
    k6.deskripsi = "Penggalangan dana bantuan pengobatan.";
    k6.target = 6000000;
    k6.terkumpul = 0;
    k6.status = "Ditolak";
    tambahNodeAkhir(k6);

    // 4. Data transaksi donasi
    Transaksi t1;
    t1.idTransaksi = "TRX0001";
    t1.idKampanye = "KMP001";
    t1.namaDonatur = "Ahmad Fauzi";
    t1.nominal = 500000;
    pushStack(t1);

    Transaksi t2;
    t2.idTransaksi = "TRX0002";
    t2.idKampanye = "KMP001";
    t2.namaDonatur = "Siti Aisyah";
    t2.nominal = 1000000;
    pushStack(t2);

    Transaksi t3;
    t3.idTransaksi = "TRX0003";
    t3.idKampanye = "KMP002";
    t3.namaDonatur = "Muhammad Rizki";
    t3.nominal = 2000000;
    pushStack(t3);

    Transaksi t4;
    t4.idTransaksi = "TRX0004";
    t4.idKampanye = "KMP003";
    t4.namaDonatur = "Nurul Hidayah";
    t4.nominal = 750000;
    pushStack(t4);

    nomorTransaksi = 5;

    cout << "Data dummy berhasil dibuat.\n";
}






// 24. BERSIHKAN MEMORI
void bersihkanLinkedList() {
    while (head != NULL) {
        NodeKampanye *hapus = head;
        head = head->next;
        delete hapus;
    }
}

void bersihkanStack() {
    while (topStack != NULL) {
        NodeStack *hapus = topStack;
        topStack = topStack->next;
        delete hapus;
    }
}

// 25. MENU UTAMA
void tampilkanMenu() {
    cout << "\n";
    cout << "============================================\n";
    cout << "          BANTUIN - SISTEM DONASI\n";
    cout << "============================================\n";
    cout << " 1. Tampilkan Daftar Kampanye\n";
    cout << " 2. Ajukan Kampanye\n";
    cout << " 3. Verifikasi Kampanye\n";
    cout << " 4. Donasi Kampanye\n";
    cout << " 5. Riwayat Transaksi\n";
    cout << " 6. Batalkan Donasi Terakhir (Undo)\n";
    cout << " 7. Cari Kampanye\n";
    cout << " 8. Urutkan Kampanye (Bubble Sort)\n";
    cout << " 9. Hapus Kampanye\n";
    cout << " 0. Keluar\n";
    cout << "============================================\n";
}

// 26. MAIN PROGRAM
int main() {

    int pilihan = -1;

    // Inisialisasi struktur data
    inisialisasiQueue();

    // Memuat seluruh data dari file
    muatKampanye();
    muatQueue();
    muatStack();
    muatNomorTransaksi();

    // Membuat data dummy jika belum ada data kampanye
    if (head == NULL) {
        isiDataDummy();
        simpanSemuaData();
    }

    cout << "\n============================================\n";
    cout << "       SELAMAT DATANG DI BANTUIN\n";
    cout << "============================================\n";
    cout << "Data berhasil dimuat dari penyimpanan lokal.\n";

    do {
        tampilkanMenu();

        pilihan = inputMenu();

        switch (pilihan) {

            case 1:
                tampilkanKampanye();
                break;

            case 2:
                ajukanKampanye();
                simpanSemuaData();
                break;

            case 3:
                verifikasiKampanye();
                simpanSemuaData();
                break;

            case 4:
                donasiKampanye();
                simpanSemuaData();
                break;

            case 5:
                tampilkanRiwayat();
                break;

            case 6:
                batalkanDonasi();
                simpanSemuaData();
                break;

            case 7:
                cariKampanye();
                break;

            case 8:
                sortingKampanye();
                simpanSemuaData();
                break;

            case 9:
                hapusKampanye();
                simpanSemuaData();
                break;

            case 0:
                simpanSemuaData();

                cout << "\nData berhasil disimpan.\n";
                cout << "Terima kasih telah menggunakan BANTUIN!\n";
                break;

            default:
                cout << "Menu tidak tersedia!\n";
        }

    } while (pilihan != 0);

    // Membersihkan seluruh alokasi memori
    bersihkanLinkedList();
    bersihkanStack();

    return 0;
}
