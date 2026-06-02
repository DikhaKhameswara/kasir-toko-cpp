#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>
#include <cctype>
#include <ctime>
#include <chrono>
#include <algorithm>

using namespace std;

const string nama_file = "Stok Toko.csv";

struct Barang{
    string nama;
    int stok;
    int harga;
};

struct Keranjang{
    string nama;
    int qty;
    int hargaSatuan;
    int hargaTotal;
};

vector<Barang> bacaDataStok(){
    vector<Barang> dataStok;

    ifstream fileStokBaca(nama_file);
    string getBarisData;

    if(fileStokBaca.is_open()){
        while(getline(fileStokBaca, getBarisData)){
            if(getBarisData.empty()) continue;

            stringstream streamBarisData(getBarisData);
            string namaStr, stokStr, hargaStr;

            getline(streamBarisData, namaStr, ',');
            getline(streamBarisData, stokStr, ',');
            getline(streamBarisData, hargaStr);

            Barang barang;
            barang.nama = namaStr;

            try{ barang.stok = stoi(stokStr); } catch (...){ barang.stok = 0; }
            try{ barang.harga = stoi(hargaStr); } catch (...){ barang.harga = 0; }

            dataStok.push_back(barang);
        }
        fileStokBaca.close();
        }
    return dataStok;
}

void simpanDataStok(const vector<Barang>& dataStok) {
    ofstream file(nama_file);
    if (file.is_open()) {
        for (const Barang& b : dataStok) {
            file << b.nama << "," << b.stok << "," << b.harga << endl;
        }
        cout << "Berhasil menyimpan data ke file!" << endl;
    } else {
        cout << "Gagal menyimpan data ke file!" << endl;
    }
}

void tampilkanMenuCekStokToko(){
    cout << "== CEK STOK TOKO ==" << endl;

    vector <Barang> dataTotalStokBarang =  bacaDataStok();

    int len_nama = 0;

    for(Barang b : dataTotalStokBarang){
        if(b.nama.length()>len_nama){ len_nama = b.nama.length() + 5; }
    }

    string judulNamaBarang = "NAMA BARANG";
    string judulStokBarang = "STOK BARANG";
    string judulHargaBarang = "HARGA BARANG";

    cout << left << setw(5) << "No. "
         << setw(len_nama) << "NAMA BARANG"
         << setw(15) << "STOK BARANG"
         << "HARGA BARANG" <<  endl;

    cout << "--------------------------------------------------------------------------\n";

    int i=1;
    for(Barang barang: dataTotalStokBarang){
        cout << left << setw(5) << i
             << setw(len_nama) << barang.nama
             << setw(15) << barang.stok
             << barang.harga << endl;
             i++;
    }
    cout << "\n\n";
}

void tambahDataBarangBaru(){

    vector <Barang> dataTotalStokBarang = bacaDataStok();

    bool entriBarang = true;
    while (entriBarang){
        Barang barangBaru;
        cout << "Masukkan Nama Barang : ";
        getline(cin >> ws, barangBaru.nama);
        string stok,harga;
        cout << "Masukkan Stok Barang : ";
        getline(cin >> ws, stok);
        barangBaru.stok = stoi(stok);
        cout << "Masukkan Harga Barang: ";
        getline(cin >> ws, harga);
        barangBaru.harga = stoi(harga);

        int n;
        cout << "\n\n";
        cout << "-- Entri Barang Baru --"<<endl;
        cout << "Nama Barang : " << barangBaru.nama << endl;
        cout << "Stok Barang : " << barangBaru.stok << endl;
        cout << "Harga Barang: " << barangBaru.harga << endl;
        cout << "\nApakah anda akan menyimpan barang tersebut?" << endl;
        cout << "1. Ya" << endl;
        cout << "2. Tidak" << endl;
        cout << "Ketikkan angka saja (misal:1): ";
        cin >>  n;

        if( n==1 ){
            dataTotalStokBarang.push_back(barangBaru);
            simpanDataStok(dataTotalStokBarang);
        }
        else {
            cout << "Data Tidak Jadi Disimpan!" << endl;
        }

        cout << "\nIngin Entri Barang Baru Kembali?" << endl;
        cout << "1. Ya" << endl;
        cout << "2. Tidak" << endl;
        cout << "Silakan Masukkan Pilihanmu, ketikkan angka saja (misal:1): ";
        cin >> n;

        if( n== 1){
            continue;
        }
        else {
            entriBarang = false;
            cout << "Entri Barang Baru Berakhir" << endl;
        }
    }
}

void editStokBarang(){

    vector <Barang> dataTotalStokBarang = bacaDataStok();

    string keyword;
    cout << "Masukkan Nama Barang Yang Ingin Diedit: ";
    getline(cin >> ws, keyword);

    for( char &huruf : keyword ){
        huruf = tolower(huruf);
    }

    bool ketemu = false;

    vector<Barang> dataBarangContainsKeyword;
    int len_nama = 0;
    for(Barang barang : dataTotalStokBarang){

        string namaBarang = barang.nama;
        for( char &huruf : namaBarang ){
            huruf = tolower(huruf);
        }

        if (namaBarang.find(keyword) != string::npos){
            dataBarangContainsKeyword.push_back(barang);

            if( barang.nama.length() > len_nama){
                    len_nama = barang.nama.length() + 5;
            }
            ketemu = true;
        }
    }
    if(ketemu){

        string judulNamaBarang = "NAMA BARANG";
        string judulStokBarang = "STOK BARANG";
        string judulHargaBarang = "HARGA BARANG";

        cout << left << setw(5) << "No. "
             << setw(len_nama) << "NAMA BARANG"
             << setw(15) << "STOK BARANG"
             << "HARGA BARANG" <<  endl;
        cout << "--------------------------------------------------------------------------\n";

        int i=1;
        for(Barang barang: dataBarangContainsKeyword){
            cout << left << setw(5) << i
                 << setw(len_nama) << barang.nama
                 << setw(15) << barang.stok
                 << barang.harga << endl;
            i++;
        }

        string namaBarangEdit;
        cout << "\n\nBarang Yang Mana Yang Ingin Diubah?" << endl;
        cout << "Masukkan Nama Barang Yang Lengkap: ";
        getline(cin >> ws, namaBarangEdit);

        int n;
        for(Barang &barang : dataTotalStokBarang){
            if (barang.nama.find(namaBarangEdit) != string::npos){
                cout << "Nama Barang: " << barang.nama << endl;
                cout << "Stok Barang: " << barang.stok << endl;
                cout << "Harga Barang: " << barang.harga << endl;

                cout << "\nIngin Rubah Nama Barang?" << endl;
                cout << "1. Ya  ><  2. Tidak | Masukkan Pilihanmu: ";
                cin >> n ;
                if( n==1){
                    cout << "Masukkan Nama Barang : ";
                    getline(cin >> ws, barang.nama);
                }
                string stok,harga;
                cout << "\nIngin Rubah Stok Barang?" << endl;
                cout << "1. Ya  ><  2. Tidak | Masukkan Pilihanmu: ";
                cin >> n ;
                if( n==1){
                    cout << "Masukkan Stok Barang : ";
                    getline(cin >> ws, stok);
                    barang.stok = stoi(stok);
                }
                cout << "\nIngin Rubah Harga Barang?" << endl;
                cout << "1. Ya  ><  2. Tidak | Masukkan Pilihanmu: ";
                cin >> n ;
                if( n==1){
                    cout << "Masukkan Harga Barang : ";
                    getline(cin >> ws, harga);
                    barang.harga = stoi(harga);
                }
                cout << "Barang Telah Diedit!" << endl;
                break;
            }
        }
        simpanDataStok(dataTotalStokBarang);
    }
    else {
        cout << "Barang dengan keyword: " << keyword << " .Tidak Ditemukan!" << endl;
    }
}

void tampilkanMenuEditStokToko(){
    tampilkanMenuCekStokToko();
    int pil1 = 0;
    cout << "Apa yang ingin anda lakukan?" << endl;
    cout << "1. Tambah Barang Baru" << endl;
    cout << "2. Edit Stok Barang" << endl;
    cout << "Silakan pilih: ";
    cin >> pil1;

    switch (pil1){
        case 1:
            cout << "Tambah Barang" << endl;
            tambahDataBarangBaru();
            break;
        case 2:
            cout << "Edit Stok Barang" << endl;
            editStokBarang();
            break;
        default:
            cout << "Tidak ada pilihan tersebut!" << endl;
            break;
    }
}

string waktuTransaksi(){

    auto sekarang = chrono::system_clock::now();
    time_t waktu = chrono::system_clock::to_time_t(sekarang);

    tm* waktuLokal = localtime(&waktu);

    ostringstream oss;

    oss << put_time(waktuLokal, "%d/%m/%Y %H:%M");

    return oss.str();
}

void tampilkanMenuKasir(){

    tampilkanMenuCekStokToko();

    cout << "== MENU KASIR ==" << endl;

    vector <Barang> dataTotalStokBarang = bacaDataStok();
    vector <Keranjang> dataKeranjang;

    bool loop = true;
    while(loop){
        string keyword;
        cout << "Nama Barang Lengkap: ";
        getline(cin >> ws, keyword);

        auto it = find_if(dataTotalStokBarang.begin(), dataTotalStokBarang.end(), [&keyword](const Barang& b){
                          return b.nama == keyword;
                });

        if(it != dataTotalStokBarang.end()){
            int qty=0;
            cout << "qty: ";
            cin >> qty;

            int ans;
            cout << "\nNama Barang: " << it -> nama << endl;
            cout << "qty: " << qty << endl;
            cout << "Apakah Sudah benar? 1. Ya  ><  2. Tidak |Pilihan: ";
            cin >> ans;
            if( ans==1 ){
                Keranjang barangKeranjang;
                barangKeranjang.nama = it -> nama;
                barangKeranjang.qty = qty;
                barangKeranjang.hargaSatuan = it -> harga;
                barangKeranjang.hargaTotal = (it -> harga) * qty;
                dataKeranjang.push_back(barangKeranjang);
                cout << "Barang sudah dimasukkan!\n" << endl;
            }
        }
        else {
            cout << "Maaf, barang tidak ditemukan!\n" << endl;
        }

        int pil1;
        cout << "Ada tambahan barang? 1. Ya  ><  2. Tidak  |Pilihan: ";
        cin >> pil1;
        cout << "\n";
        if(pil1!=1){
            loop = false;
        }
    }
    cout << "\n*** STRUK TRANSAKSI ***" << endl;
    cout << "Waktu Transaksi: " << waktuTransaksi();
    cout << "\n\n";

    int i = 1;
    int hargaTotal = 0;
    int uangPembayaran = 0;
    for(Keranjang krj : dataKeranjang){
        cout << i << ". " << krj.nama << "  -  " << krj.qty << "  -  " << krj.hargaSatuan << "  -  " << krj.hargaTotal << endl;
        i+=1;
        hargaTotal += krj.hargaTotal;
    }
    cout << "\nHarga Total : " << hargaTotal << endl;
    int pil2;
    cout << "Lanjutkan Pembayaran? 1. Ya  ><  2. Tidak  |Pilihan: ";
    cin >> pil2;
    if(pil2==1){

        do{
            cout << "Uang Pembayaran: ";
            cin >> uangPembayaran;
            if( uangPembayaran < hargaTotal ){ cout << "Uang Pembayaran Kurang!" << endl; }
            else { cout << "Kembalian: " << uangPembayaran - hargaTotal << endl; }
        }while(uangPembayaran < hargaTotal);

        for(Keranjang brgKeranjang : dataKeranjang){
            for(Barang &barang : dataTotalStokBarang){
                if(barang.nama.find(brgKeranjang.nama) != string::npos){
                    barang.stok -= brgKeranjang.qty;
                }
            }
        }
        simpanDataStok(dataTotalStokBarang);
    }
}



void tampilkanMenuUtama(){
    int pil = 0;
    while(pil != 4){
        cout << "\nSilakan ketikkan saja angka menu pilihanmu" << endl;
        cout << "1. Cek Stok Toko" << endl;
        cout << "2. Edit Stok Toko" << endl;
        cout << "3. Menu Kasir" << endl;
        cout << "4. Akhiri Program Kasir" << endl;
        cout << "Mau ke menu mana? (ketikkan hanya angka saja misal: 1): ";
        cin >> pil;

        switch(pil){
            case 1:
                tampilkanMenuCekStokToko();
                break;
            case 2:
                tampilkanMenuEditStokToko();
                break;
            case 3:
                tampilkanMenuKasir();
                break;
            case 4:
                cout << "Program Diakhiri, Terima kasih telah menggunakan sistem ini" << endl;
                break;
            default:
                cout << "Maaf Pilihanmu Tidak ada, silakan periksa kembali" << endl;
                break;
        }
    }
}


int main()
{
    cout << "=== SELAMAT DATANG DI TOKO DIKHA GALUH ===" << endl;
    tampilkanMenuUtama();
    return 0;
}
