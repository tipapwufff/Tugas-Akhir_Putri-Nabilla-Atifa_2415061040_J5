#include <iostream>
using namespace std;

struct Node {
    int id; string nama;
    Node *left, *right;
    Node(int i, string n) : id(i), nama(n), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int id, string nama) {
    if (!root) return new Node(id, nama);
    if (id < root->id) root->left = insertNode(root->left, id, nama);
    else if (id > root->id) root->right = insertNode(root->right, id, nama);
    return root;
}

bool searchNode(Node* root, int id) {
    if (!root) return false;
    if (root->id == id) return true;
    return id < root->id ? searchNode(root->left, id) : searchNode(root->right, id);
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

void tampil(Node* root) {
    if (!root) return;
    tampil(root->left);
    cout << "ID: " << root->id << " | Nama: " << root->nama << endl;
    tampil(root->right);
}

int countNode(Node* root) {
    return root ? 1 + countNode(root->left) + countNode(root->right) : 0;
}

int main() {
    Node* root = nullptr;
    int pilih, id; string nama;

    do {
        cout << "\n=== Sistem Tiket (BST) ===\n"
             << "1. Tambah Tiket\n2. Cari Tiket\n3. Lihat Semua\n"
             << "4. Lihat ID Tiket Terkecil\n5. Hitung Jumlah Tiket\n6. Keluar\nPilih: ";
        cin >> pilih;

        switch (pilih) {
        case 1:
            cout << "ID: "; cin >> id;
            cout << "Nama: "; cin.ignore(); getline(cin, nama);
            root = insertNode(root, id, nama);
            cout << "Tiket disimpan!\n"; break;
        case 2:
            cout << "Cari ID: "; cin >> id;
            cout << (searchNode(root, id) ? "Tiket ditemukan!\n" : "Tidak ditemukan!\n"); break;
        case 3:
            cout << "\n=== Daftar Tiket ===\n"; tampil(root); break;
        case 4:
            if (auto m = findMin(root))
                cout << "ID Tiket Terkecil: " << m->id << " (" << m->nama << ")\n";
            else cout << "Belum ada tiket.\n"; break;
        case 5:
            cout << "Total Tiket: " << countNode(root) << endl; break;
        }
    } while (pilih != 6);

    cout << "Terima kasih!\n";
}
