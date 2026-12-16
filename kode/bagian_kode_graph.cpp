// ============================================================
// Bagian Natan - Graph, Dijkstra, dan Heap
// Potongan kode ini diambil dari proyek utuh. Berkas ini bukan
// program mandiri: gabungkan ke src/core.cpp atau
// src/mainwindow.cpp pada repositori sebelum membangun.
// ============================================================

#include "core.h"

#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <algorithm>

QVector<Vehicle> ParkingStore::durationRanking() const
{
    QVector<Vehicle> heap = insertionOrder();
    const int n = heap.size();
    auto less = [](const Vehicle &a, const Vehicle &b) {
        if (a.minutes != b.minutes) return a.minutes < b.minutes;
        return a.plate.compare(b.plate) < 0;
    };
    auto siftDown = [&](int i) {
        while (true)
        {
            int best = i;
            int l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less(heap[best], heap[l])) best = l;
            if (r < n && less(heap[best], heap[r])) best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]);
            i = best;
        }
    };
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(i);
    for (int end = n - 1; end > 0; --end)
    {
        std::swap(heap[0], heap[end]);
        auto siftRange = [&](int i, int size) {
            while (true)
            {
                int best = i;
                int l = 2 * i + 1, r = 2 * i + 2;
                if (l < size && less(heap[best], heap[l])) best = l;
                if (r < size && less(heap[best], heap[r])) best = r;
                if (best == i) break;
                std::swap(heap[i], heap[best]);
                i = best;
            }
        };
        siftRange(0, end);
    }
    std::reverse(heap.begin(), heap.end());
    return heap;
}

QVector<QString> ParkingStore::buildings()
{
    return {"A", "B", "C", "D", "E", "F"};
}

QVector<Edge> ParkingStore::adjacency(const QString &building)
{
    static const QHash<QString, QVector<Edge>> graph = {
        {"A", {{"B", 350}, {"C", 600}}},
        {"B", {{"A", 350}, {"C", 250}, {"D", 700}}},
        {"C", {{"A", 600}, {"B", 250}, {"D", 400}, {"E", 900}}},
        {"D", {{"B", 700}, {"C", 400}, {"E", 300}, {"F", 800}}},
        {"E", {{"C", 900}, {"D", 300}, {"F", 450}}},
        {"F", {{"D", 800}, {"E", 450}}}
    };
    return graph.value(building);
}

QVector<QString> ParkingStore::shortestPath(const QString &from, const QString &to, int *totalMeters)
{
    QVector<QString> result;
    if (totalMeters) *totalMeters = 0;
    if (from == to)
    {
        result.append(from);
        return result;
    }

    QHash<QString, int> dist;
    QHash<QString, QString> prev;
    QHash<QString, bool> visited;
    for (const QString &b : buildings()) dist[b] = 1000000000;
    dist[from] = 0;

    struct Item { int d; QString node; };
    QVector<Item> heap;
    heap.append({0, from});

    auto less = [](const Item &a, const Item &b) { return a.d < b.d; };
    auto siftDown = [&](int i) {
        const int n = heap.size();
        while (true)
        {
            int best = i;
            int l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && less(heap[l], heap[best])) best = l;
            if (r < n && less(heap[r], heap[best])) best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]);
            i = best;
        }
    };
    auto siftUp = [&](int i) {
        while (i > 0)
        {
            int p = (i - 1) / 2;
            if (!less(heap[i], heap[p])) break;
            std::swap(heap[i], heap[p]);
            i = p;
        }
    };
    auto push = [&](const Item &it) { heap.append(it); siftUp(heap.size() - 1); };
    auto pop = [&]() {
        Item top = heap[0];
        heap[0] = heap.last();
        heap.removeLast();
        if (!heap.isEmpty()) siftDown(0);
        return top;
    };

    while (!heap.isEmpty())
    {
        Item cur = pop();
        if (visited.value(cur.node, false)) continue;
        visited[cur.node] = true;
        if (cur.node == to) break;
        for (const Edge &e : adjacency(cur.node))
        {
            if (visited.value(e.to, false)) continue;
            int nd = cur.d + e.meters;
            if (nd < dist.value(e.to, 1000000000))
            {
                dist[e.to] = nd;
                prev[e.to] = cur.node;
                push({nd, e.to});
            }
        }
    }

    if (dist.value(to, 1000000000) >= 1000000000) return result;
    QString at = to;
    while (true)
    {
        result.prepend(at);
        if (at == from) break;
        at = prev.value(at);
        if (at.isEmpty()) return QVector<QString>{};
    }
    if (totalMeters) *totalMeters = dist[to];
    return result;
}
