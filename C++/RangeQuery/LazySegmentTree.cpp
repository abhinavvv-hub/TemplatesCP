struct Node {
    int val, len;
    Node() : val(0), len(0) {}
    Node(int v, int l) : val(v), len(l) {}
};

struct LazyTag {
    int val;
    bool active;
    LazyTag() : val(0), active(false) {}
    LazyTag(int v) : val(v), active(true) {}
};

template <typename T, typename U>
class LazySegmentTree {
    vector<T> segment;
    vector<U> lazy;
    int sz;

    int leftNode(int n) { return 2 * n + 1; }
    int rightNode(int n) { return 2 * n + 2; }
    int mid(int l, int r) { return l + (r - l) / 2; }

    T merge(const T& a, const T& b) {
        return T(a.val + b.val, a.len + b.len);
    }

    void apply(int node, const U& tag) {
        segment[node].val += tag.val * segment[node].len;
        lazy[node].val += tag.val;
        lazy[node].active = true;
    }

    void push(int node, int start, int end) {
        if (!lazy[node].active) return;
        if (start != end) {
            apply(leftNode(node), lazy[node]);
            apply(rightNode(node), lazy[node]);
        }
        lazy[node] = U();
    }

    void build(const vector<T>& arr, int node, int start, int end) {
        if (start == end) {
            segment[node] = arr[start];
            return;
        }
        int m = mid(start, end);
        build(arr, leftNode(node), start, m);
        build(arr, rightNode(node), m + 1, end);
        segment[node] = merge(segment[leftNode(node)], segment[rightNode(node)]);
    }

    void updateRange_(int node, int start, int end, int l, int r, const U& tag) {
        if (r < start || end < l) return;
        if (l <= start && end <= r) {
            apply(node, tag);
            return;
        }
        push(node, start, end);
        int m = mid(start, end);
        updateRange_(leftNode(node), start, m, l, r, tag);
        updateRange_(rightNode(node), m + 1, end, l, r, tag);
        segment[node] = merge(segment[leftNode(node)], segment[rightNode(node)]);
    }

    T query_(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return T();
        if (l <= start && end <= r) return segment[node];
        push(node, start, end);
        int m = mid(start, end);
        T left = query_(leftNode(node), start, m, l, r);
        T right = query_(rightNode(node), m + 1, end, l, r);
        return merge(left, right);
    }

public:
    explicit LazySegmentTree(const vector<T>& arr) : sz(static_cast<int>(arr.size())) {
        segment.assign(4 * max(1ll, sz), T());
        lazy.assign(4 * max(1ll, sz), U());
        if (sz > 0) build(arr, 0, 0, sz - 1);
    }

    void updateRange(int l, int r, const U& tag) {
        if (sz == 0 || l > r || l < 0 || r >= sz) return;
        updateRange_(0, 0, sz - 1, l, r, tag);
    }

    void update(int idx, const U& tag) {
        updateRange(idx, idx, tag);
    }

    T query(int l, int r) {
        if (sz == 0 || l > r || l < 0 || r >= sz) return T();
        return query_(0, 0, sz - 1, l, r);
    }
};
