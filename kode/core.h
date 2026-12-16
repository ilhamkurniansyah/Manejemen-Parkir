#pragma once

#include <QString>
#include <QStringList>
#include <QVector>
#include <QHash>

struct Vehicle
{
    QString id;
    QString plate;
    QString owner;
    QString color;
    QString brand;
    QString kind;
    QString building;
    int slot = 0;
    QString entry;
    int minutes = 0;
    QString status;
};

struct Edge
{
    QString to;
    int meters = 0;
};

class ParkingStore
{
public:
    static constexpr int CAPACITY = 120;

    ParkingStore();
    ~ParkingStore();

    ParkingStore(const ParkingStore &) = delete;
    ParkingStore &operator=(const ParkingStore &) = delete;

    bool add(const Vehicle &v, QString *error = nullptr);
    bool remove(const QString &id, QString *error = nullptr);
    Vehicle *findById(const QString &id) const;
    void clear();
    void restore(const QVector<Vehicle> &rows);
    QVector<Vehicle> snapshot() const;
    QVector<Vehicle> insertionOrder() const;

    void mergeSort();
    Vehicle *binarySearch(const QString &plate) const;

    void rebuildBst();
    Vehicle *bstSearch(const QString &plate) const;
    int bstHeight() const;
    int bstNodeCount() const;

    bool save(const QString &path, QString *error = nullptr) const;
    bool load(const QString &path, QString *error = nullptr);

    QVector<Vehicle> durationRanking() const;

    static QVector<QString> buildings();
    static QStringList colorNames();
    static QStringList brandNames();
    static QVector<Edge> adjacency(const QString &building);
    static QVector<QString> shortestPath(const QString &from, const QString &to, int *totalMeters);

    int size() const { return m_count; }

private:
    struct ListNode
    {
        Vehicle *value = nullptr;
        ListNode *next = nullptr;
    };

    struct BstNode
    {
        Vehicle *value = nullptr;
        BstNode *left = nullptr;
        BstNode *right = nullptr;
    };

    Vehicle *m_slots[CAPACITY]{};
    ListNode *m_head = nullptr;
    BstNode *m_root = nullptr;
    int m_count = 0;
    bool m_sorted = false;

    void merge(Vehicle **a, int left, int mid, int right, Vehicle **tmp);
    void mergeSort(Vehicle **a, int left, int right, Vehicle **tmp);
    BstNode *buildBst(int left, int right);
    void clearBst(BstNode *node);
    Vehicle *bstSearch(BstNode *node, const QString &plate) const;
    int height(BstNode *node) const;
    int nodes(BstNode *node) const;
};
