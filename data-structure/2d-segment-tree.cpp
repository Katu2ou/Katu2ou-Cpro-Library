/*
  <2 次元セグメント木 | 一点更新・矩形の集約>
    H 行 W 列の配列に対し，和・最小値・最大値などの可換モノイドの積を矩形ごとに求める．
    行と列の両方向に区間を分割するため，結合順序に依存する演算には使えない．

    [使い方]
      SegmentTree2D<T> seg(H,W,op,e);  op(a,b) は 2 値の積，e() は単位元を返す関数．
      seg.init(H,W) は値を全て単位元に戻してサイズを変更する．以下は 0 始まりの (行,列)．
      seg.set(i,j,x) で葉だけを設定し，初期値を入れ終えたら seg.build() で親を構築する．
      seg.update(i,j,x) は構築後の 1 点を上書きし，関係する親も再計算する．
      seg.get(i,j) または seg(i,j) はその位置の値を T で返す．
      seg.query(i1,j1,i2,j2) は [i1,i2) × [j1,j2) の積を T で返す．空矩形なら e()．

    [使用例]
      SegmentTree2D<int> seg(2, 3, plus<int>{}, [] { return 0; });
      seg.set(0, 1, 4);
      seg.build();
      seg.update(1, 2, 7);
      int sum = seg.query(0, 1, 2, 3);  // 11

    [計算量・制約]
      初期化・構築と空間は O(HW)．set, get は O(1)，update, query は O(log(H+1) log(W+1))．
      内部の H, W はそれぞれ 2 冪に切り上げられる．領域 4*H*W が int とメモリに収まること．

    [参照] https://nyaannyaan.github.io/library/data-structure-2d/2d-segment-tree.hpp.html
    [変更] ChatGPT による ACL 風のインターフェースへの調整．
*/

template <typename T>
struct SegmentTree2D {
 private:
  // 2次元セグメント木内部でのインデックス計算
  int id(int h, int w) const { return h * 2 * W + w; }

 public:
  int H, W;
  vector<T> seg;
  // 区間演算子 f と、単位元を返す関数 identity を保持
  const function<T(const T&, const T&)> f;
  const function<T()> identity;

  // コンストラクタ：行数 h, 列数 w, 演算子 _f, 単位元を返す関数 _identity を受け取る
  SegmentTree2D(int h, int w, function<T(const T&, const T&)> _f, function<T()> _identity)
      : f(_f), identity(_identity) {
    init(h, w);
  }

  // H, W を2の冪乗に拡大し、セグメント木の内部配列を初期化
  void init(int h, int w) {
    H = W = 1;
    while (H < h) H <<= 1;
    while (W < w) W <<= 1;
    seg.assign(4 * H * W, identity());
  }

  // リーフノードの値を設定する（build前に呼ぶ）
  void set(int h, int w, const T& x) { seg[id(h + H, w + W)] = x; }

  // セグメント木の構築
  void build() {
    // 縦方向（h方向）の構築
    for (int w = W; w < 2 * W; w++) {
      for (int h = H - 1; h > 0; h--) {
        seg[id(h, w)] = f(seg[id(2 * h, w)], seg[id(2 * h + 1, w)]);
      }
    }
    // 横方向（w方向）の構築
    for (int h = 0; h < 2 * H; h++) {
      for (int w = W - 1; w > 0; w--) {
        seg[id(h, w)] = f(seg[id(h, 2 * w)], seg[id(h, 2 * w + 1)]);
      }
    }
  }

  // 指定位置の値を取得
  T get(int h, int w) const { return seg[id(h + H, w + W)]; }
  T operator()(int h, int w) const { return get(h, w); }

  // 指定位置の値を更新し、上位の節点も再計算
  void update(int h, int w, const T& x) {
    h += H, w += W;
    seg[id(h, w)] = x;
    for (int i = h >> 1; i > 0; i >>= 1) {
      seg[id(i, w)] = f(seg[id(2 * i, w)], seg[id(2 * i + 1, w)]);
    }
    for (; h > 0; h >>= 1) {
      for (int j = w >> 1; j > 0; j >>= 1) {
        seg[id(h, j)] = f(seg[id(h, 2 * j)], seg[id(h, 2 * j + 1)]);
      }
    }
  }

  // 横方向の区間クエリの補助関数
  T _inner_query(int h, int w1, int w2) {
    T res = identity();
    for (; w1 < w2; w1 >>= 1, w2 >>= 1) {
      if (w1 & 1) { res = f(res, seg[id(h, w1)]); w1++; }
      if (w2 & 1) { w2--; res = f(res, seg[id(h, w2)]); }
    }
    return res;
  }

  // 半開区間 [h1, w1) から [h2, w2) のクエリ
  T query(int h1, int w1, int h2, int w2) {
    if (h1 >= h2 || w1 >= w2) return identity();
    T res = identity();
    h1 += H, h2 += H, w1 += W, w2 += W;
    for (; h1 < h2; h1 >>= 1, h2 >>= 1) {
      if (h1 & 1) { res = f(res, _inner_query(h1, w1, w2)); h1++; }
      if (h2 & 1) { h2--; res = f(res, _inner_query(h2, w1, w2)); }
    }
    return res;
  }
};

