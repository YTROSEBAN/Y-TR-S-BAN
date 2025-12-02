#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ==============================
// Hàm tiện ích
// ==============================
bool isExit(const string& s) {
    return (s == "x" || s == "X");
}

void Breadcrumb(const string& path) {
    system("cls");
    cout << "==============================================\n";
    cout << " QUAN LY NGAN HANG --> " << path << "\n";
    cout << "==============================================\n\n";
}

// ==============================
// Lớp cơ sở trừu tượng CTaiKhoan
// ==============================
class CTaiKhoan {
protected:
    string maTaiKhoan;
    string tenChuTaiKhoan;
    double soDu;

public:
    CTaiKhoan() : soDu(0) {}
    virtual ~CTaiKhoan() {}

    virtual void Nhap() {
        cout << "(Nhap 'x' de thoat) \n";

        cout << "Nhap ma tai khoan: ";
        cin >> maTaiKhoan;
        if (isExit(maTaiKhoan)) { maTaiKhoan.clear(); return; }

        cin.ignore();
        cout << "Nhap ten chu tai khoan: ";
        getline(cin, tenChuTaiKhoan);
        if (isExit(tenChuTaiKhoan)) { maTaiKhoan.clear(); return; }

        string temp;
        cout << "Nhap so du: ";
        cin >> temp;
        if (isExit(temp)) { maTaiKhoan.clear(); return; }
        soDu = stod(temp);
    }

    virtual void Xuat() const {
        cout << "MaTK: " << maTaiKhoan
             << " | Ten: " << tenChuTaiKhoan
             << " | So du: " << soDu;
    }

    virtual void GuiTien(double soTien) { soDu += soTien; }

    virtual bool RutTien(double soTien) {
        if (soDu >= soTien) {
            soDu -= soTien;
            return true;
        }
        return false;
    }

    virtual string LoaiTaiKhoan() const = 0;

    string getMaTK() const { return maTaiKhoan; }
    string getTen() const { return tenChuTaiKhoan; }
    double getSoDu() const { return soDu; }

    virtual void GhiFile(ofstream& f) const {
        f << LoaiTaiKhoan() << "\n"
          << maTaiKhoan << "\n"
          << tenChuTaiKhoan << "\n"
          << soDu << "\n";
    }

    virtual void DocFile(ifstream& f) {
        getline(f, maTaiKhoan);
        getline(f, tenChuTaiKhoan);
        f >> soDu;
        f.ignore();
    }
};

// ==============================
// Tài khoản tiết kiệm
// ==============================
class CTaiKhoanTietKiem : public CTaiKhoan {
private:
    double laiSuat;
    int soThangGui;

public:
    CTaiKhoanTietKiem() : laiSuat(0), soThangGui(0) {}

    void Nhap() override {
        CTaiKhoan::Nhap();
        if (maTaiKhoan.empty()) return;

        cout << "Nhap lai suat (%): ";
        cin >> laiSuat;
        cout << "Nhap so thang gui: ";
        cin >> soThangGui;
    }

    void Xuat() const override {
        CTaiKhoan::Xuat();
        cout << " | Lai suat: " << laiSuat
             << "% | So thang gui: " << soThangGui
             << " | Lai tinh: " << TinhLai()
             << endl;
    }

    double TinhLai() const {
        return soDu * laiSuat / 100 * soThangGui / 12;
    }

    string LoaiTaiKhoan() const override { return "TietKiem"; }

    void GhiFile(ofstream& f) const override {
        CTaiKhoan::GhiFile(f);
        f << laiSuat << "\n"
          << soThangGui << "\n";
    }

    void DocFile(ifstream& f) override {
        CTaiKhoan::DocFile(f);
        f >> laiSuat >> soThangGui;
        f.ignore();
    }
};

// ==============================
// Tài khoản tín dụng
// ==============================
class CTaiKhoanTinDung : public CTaiKhoan {
private:
    double hanMucTinDung;
    double laiSuatNo;

public:
    CTaiKhoanTinDung() : hanMucTinDung(0), laiSuatNo(0) {}

    void Nhap() override {
        CTaiKhoan::Nhap();
        if (maTaiKhoan.empty()) return;

        cout << "Nhap han muc tin dung: ";
        cin >> hanMucTinDung;
        cout << "Nhap lai suat no (%): ";
        cin >> laiSuatNo;
    }

    void Xuat() const override {
        CTaiKhoan::Xuat();
        cout << " | Han muc TD: " << hanMucTinDung
             << " | Lai suat no: " << laiSuatNo
             << "% | No hien tai: " << TinhTienNo()
             << endl;
    }

    bool RutTien(double soTien) override {
        if (soDu + hanMucTinDung >= soTien) {
            soDu -= soTien;
            return true;
        }
        return false;
    }

    double TinhTienNo() const {
        if (soDu < 0)
            return -soDu * laiSuatNo / 100;
        return 0;
    }

    string LoaiTaiKhoan() const override { return "TinDung"; }

    void GhiFile(ofstream& f) const override {
        CTaiKhoan::GhiFile(f);
        f << hanMucTinDung << "\n"
          << laiSuatNo << "\n";
    }

    void DocFile(ifstream& f) override {
        CTaiKhoan::DocFile(f);
        f >> hanMucTinDung >> laiSuatNo;
        f.ignore();
    }
};

// ==============================
// Node danh sách liên kết
// ==============================
class Node {
public:
    CTaiKhoan* data;
    Node* next;
    Node(CTaiKhoan* tk) : data(tk), next(nullptr) {}
};

// ==============================
// Danh sách tài khoản
// ==============================
class DanhSachTaiKhoan {
private:
    Node* head;

public:
    DanhSachTaiKhoan() : head(nullptr) {}
    ~DanhSachTaiKhoan() {
        while (head) {
            Node* p = head;
            head = head->next;
            delete p->data;
            delete p;
        }
    }

    void ThemTaiKhoan(CTaiKhoan* tk) {
        if (!tk || tk->getMaTK().empty()) { delete tk; return; }
        Node* node = new Node(tk);
        node->next = head;
        head = node;
    }

    CTaiKhoan* TimTaiKhoan(const string& maTK) {
        Node* p = head;
        while (p) {
            if (p->data->getMaTK() == maTK)
                return p->data;
            p = p->next;
        }
        return nullptr;
    }

    void XoaTaiKhoan(const string& maTK) {
        Node* p = head;
        Node* prev = nullptr;

        while (p) {
            if (p->data->getMaTK() == maTK) {
                if (prev == nullptr) head = p->next;
                else prev->next = p->next;

                delete p->data;
                delete p;
                cout << ">> Da xoa tai khoan!\n";
                return;
            }
            prev = p;
            p = p->next;
        }
        cout << ">> Khong tim thay tai khoan!\n";
    }

    void HienThiDanhSach() const {
        if (!head) {
            cout << "\n>> Danh sach trong!\n";
            return;
        }
        Node* p = head;
        while (p) {
            p->data->Xuat();
            p = p->next;
        }
    }

    void GhiFile(const string& tenFile) const {
        if (!head) {
            cout << ">> Danh sach rong, khong co gi de luu!\n";
            return;
        }
        ofstream f(tenFile);
        Node* p = head;
        while (p) {
            p->data->GhiFile(f);
            f << "---\n";
            p = p->next;
        }
        f.close();
        cout << ">> Da luu file thanh cong!\n";
    }

    void DocFile(const string& tenFile) {
        // XÓA DANH SÁCH CŨ
        while (head) {
            Node* p = head;
            head = head->next;
            delete p->data;
            delete p;
        }

        ifstream f(tenFile);
        if (!f) {
            cout << ">> Khong mo duoc file!\n";
            return;
        }

        string loai;
        while (getline(f, loai)) {
            if (loai.empty()) continue;

            CTaiKhoan* tk = nullptr;
            if (loai == "TietKiem") tk = new CTaiKhoanTietKiem();
            else if (loai == "TinDung") tk = new CTaiKhoanTinDung();
            else continue;

            tk->DocFile(f);
            ThemTaiKhoan(tk);

            string sep;
            getline(f, sep);
        }

        f.close();
        cout << ">> Doc file thanh cong!\n";
    }
};

// ==============================
// MAIN MENU
// ==============================
int main() {
    DanhSachTaiKhoan ds;
    int chon;

    do {
        system("cls");
        cout << "\n=== QUAN LY NGAN HANG ===";
        cout << "\n1. Them tai khoan moi";
        cout << "\n2. Xoa tai khoan";
        cout << "\n3. Sua thong tin (chua lam)";
        cout << "\n4. Tim kiem tai khoan";
        cout << "\n5. Gui tien";
        cout << "\n6. Rut tien";
        cout << "\n7. Hien thi danh sach";
        cout << "\n8. Luu danh sach vao file";
        cout << "\n9. Doc danh sach tu file";
        cout << "\n10. Tinh lai tai khoan tiet kiem";
        cout << "\n11. Tinh no tai khoan tin dung";
        cout << "\n0. Thoat";
        cout << "\nChon: ";
        cin >> chon;

        switch (chon) {
        case 1: {
            Breadcrumb("Them tai khoan");
            cout << "1. Tai khoan tiet kiem\n2. Tai khoan tin dung\n0. Quay lai\nChon: ";
            int loai; cin >> loai;
            if (loai == 0) break;
            CTaiKhoan* tk = nullptr;
            if (loai == 1)
                tk = new CTaiKhoanTietKiem();
            else if (loai == 2)
                tk = new CTaiKhoanTinDung();
            else {
                cout << ">> Lua chon khong hop le!\n";
                break;
            }
            tk->Nhap();
            ds.ThemTaiKhoan(tk);
            break;
        }

        case 2: {
            Breadcrumb("Xoa tai khoan");
            cout << "Nhap ma TK can xoa: ";
            string ma; cin >> ma;
            ds.XoaTaiKhoan(ma);
            break;
        }

        case 4: {
            Breadcrumb("Tim kiem tai khoan");
            cout << "Nhap ma TK: ";
            string ma; cin >> ma;
            CTaiKhoan* tk = ds.TimTaiKhoan(ma);
            if (tk) tk->Xuat();
            else cout << ">> Khong tim thay!\n";
            break;
        }

        case 7:
            Breadcrumb("Danh sach tai khoan");
            ds.HienThiDanhSach();
            break;

        case 8:
            ds.GhiFile("tr.txt");
            break;

        case 9:
            ds.DocFile("tr.txt");
            break;

        case 10: {
            Breadcrumb("Tinh lai tai khoan tiet kiem");
            cout << "Nhap ma TK: ";
            string ma; cin >> ma;
            CTaiKhoan* tk = ds.TimTaiKhoan(ma);
            CTaiKhoanTietKiem* tktk = dynamic_cast<CTaiKhoanTietKiem*>(tk);
            if (tktk)
                cout << ">> Lai tinh duoc: " << tktk->TinhLai() << " VND\n";
            else
                cout << ">> Tai khoan khong phai tiet kiem hoac khong ton tai!\n";
            break;
        }

        case 11: {
            Breadcrumb("Tinh no tai khoan tin dung");
            cout << "Nhap ma TK: ";
            string ma; cin >> ma;
            CTaiKhoan* tk = ds.TimTaiKhoan(ma);
            CTaiKhoanTinDung* tktd = dynamic_cast<CTaiKhoanTinDung*>(tk);
            if (tktd)
                cout << ">> Tien no hien tai: " << tktd->TinhTienNo() << " VND\n";
            else
                cout << ">> Tai khoan khong phai tin dung hoac khong ton tai!\n";
            break;
        }

        case 0:
            cout << ">> Thoat chuong trinh...\n";
            break;

        default:
            cout << ">> Lua chon khong hop le!\n";
        }

        system("pause");
    } while (chon != 0);

    return 0;
}
