#include "core.h"

#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <algorithm>

ParkingStore::ParkingStore() = default;

ParkingStore::~ParkingStore()
{
    clear();
}

void ParkingStore::clear()
{
    clearBst(m_root);
    m_root = nullptr;

    ListNode *node = m_head;
    while (node)
    {
        ListNode *next = node->next;
        delete node->value;
        delete node;
        node = next;
    }
    m_head = nullptr;

    for (int i = 0; i < m_count; ++i) m_slots[i] = nullptr;
    m_count = 0;
    m_sorted = false;
}

bool ParkingStore::add(const Vehicle &v, QString *error)
{
    if (m_count >= CAPACITY)
    {
        if (error) *error = "Kapasitas papan penuh.";
        return false;
    }
    if (findById(v.id))
    {
        if (error) *error = "ID sudah terpakai.";
        return false;
    }
    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i]->plate.compare(v.plate, Qt::CaseInsensitive) == 0)
        {
            if (error) *error = "Plat kendaraan sudah terdaftar.";
            return false;
        }
    }

    Vehicle *copy = new Vehicle(v);
    ListNode *node = new ListNode{copy, nullptr};
    if (!m_head)
    {
        m_head = node;
    }
    else
    {
        ListNode *tail = m_head;
        while (tail->next) tail = tail->next;
        tail->next = node;
    }

    m_slots[m_count++] = copy;
    m_sorted = false;
    rebuildBst();
    return true;
}

bool ParkingStore::remove(const QString &id, QString *error)
{
    ListNode *prev = nullptr;
    ListNode *cur = m_head;
    while (cur && cur->value->id != id)
    {
        prev = cur;
        cur = cur->next;
    }
    if (!cur)
    {
        if (error) *error = "Data tidak ditemukan.";
        return false;
    }

    Vehicle *victim = cur->value;
    if (prev) prev->next = cur->next;
    else m_head = cur->next;
    delete cur;

    for (int i = 0; i < m_count; ++i)
    {
        if (m_slots[i] == victim)
        {
            for (int j = i; j < m_count - 1; ++j) m_slots[j] = m_slots[j + 1];
            m_slots[m_count - 1] = nullptr;
            --m_count;
            break;
        }
    }
    delete victim;
    m_sorted = false;
    rebuildBst();
    return true;
}

Vehicle *ParkingStore::findById(const QString &id) const
{
    for (int i = 0; i < m_count; ++i)
        if (m_slots[i]->id == id) return m_slots[i];
    return nullptr;
}

QVector<Vehicle> ParkingStore::insertionOrder() const
{
    QVector<Vehicle> out;
    out.reserve(m_count);
    for (ListNode *n = m_head; n; n = n->next) out.append(*n->value);
    return out;
}

QVector<Vehicle> ParkingStore::snapshot() const
{
    return insertionOrder();
}

void ParkingStore::restore(const QVector<Vehicle> &rows)
{
    clear();
    for (const Vehicle &v : rows) add(v);
}

bool ParkingStore::save(const QString &path, QString *error) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        if (error) *error = "Gagal menulis file: " + file.errorString();
        return false;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "id;plat;nama;warna;merek;jenis;gedung;slot;masuk;durasi;status\n";
    for (const Vehicle &v : insertionOrder())
    {
        out << v.id << ';' << v.plate << ';' << v.owner << ';' << v.color << ';'
            << v.brand << ';' << v.kind << ';' << v.building << ';'
            << QString::number(v.slot) << ';' << v.entry << ';'
            << QString::number(v.minutes) << ';' << v.status << '\n';
    }
    file.close();
    return true;
}

bool ParkingStore::load(const QString &path, QString *error)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        if (error) *error = "Gagal membaca file: " + file.errorString();
        return false;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    QString line;
    int row = 0, ok = 0;
    QVector<Vehicle> rows;
    while (in.readLineInto(&line))
    {
        ++row;
        if (line.trimmed().isEmpty()) continue;
        if (row == 1 && line.startsWith("id;")) continue;
        const QStringList f = line.split(';');
        if (f.size() < 11) continue;
        Vehicle v;
        v.id = f[0].trimmed();
        v.plate = f[1].trimmed();
        v.owner = f[2].trimmed();
        v.color = f[3].trimmed();
        v.brand = f[4].trimmed();
        v.kind = f[5].trimmed();
        v.building = f[6].trimmed();
        v.slot = f[7].toInt();
        v.entry = f[8].trimmed();
        v.minutes = f[9].toInt();
        v.status = f[10].trimmed();
        if (v.id.isEmpty() || v.plate.isEmpty()) continue;
        rows.append(v);
        ++ok;
    }
    file.close();
    restore(rows);
    if (ok == 0 && error) *error = "File tidak berisi data yang valid.";
    return ok > 0;
}

QStringList ParkingStore::colorNames()
{
    return {"Hitam", "Putih", "Silver", "Abu-abu", "Merah", "Biru", "Hijau",
            "Kuning", "Oranye", "Coklat", "Ungu", "Pink"};
}

QStringList ParkingStore::brandNames()
{
    return {"Toyota", "Honda", "Mitsubishi", "Daihatsu", "Suzuki", "Nissan",
            "Hyundai", "Kia", "Wuling", "Yamaha", "Kawasaki", "Vespa"};
}
