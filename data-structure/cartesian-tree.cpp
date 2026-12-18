/*
  <Cartesian Tree | 区間の最小値で分割した二分木>
    数列の最小要素を根とし，その左右の区間でも同じ操作を繰り返して二分木を作る．
    最小値が複数あるときは最も左の要素を選ぶ．木を左の子，自分，右の子の順にたどると元の数列になる．

    [使い方]
      CartesianTree<T> t(v); に長さ n の vector<T> を渡す．頂点番号は元の配列の添字（0 始まり）．
      t.root は根の番号．t.par[i]，t.left[i]，t.right[i] は順に親，左の子，右の子の番号．存在しなければ -1．
      閉区間 [l,r] の最小値の位置は頂点 l と r の最小共通祖先に一致する．LCA の処理は別途用意する．
      最大値を根にしたい場合は，各要素の符号を反転して渡す（オーバーフローに注意）．

    [使用例]
      CartesianTree<int> t(vector<int>{3, 1, 1});
      int root = t.root;      // 1
      int l = t.left[root];   // 0
      int r = t.right[root];  // 2

    [計算量・制約]
      n >= 1．要素を > で比較できること．各頂点をスタックに 1 回積み，高々 1 回取り出すので，
      構築は O(n) 時間・空間．根や隣接する親子の番号の取得は O(1)．

    [参照]
      https://drken1215.hatenablog.com/entry/2023/10/19/025800
*/

template<class T> struct CartesianTree {
    int root;  // root
    vector<int> par, left, right;

    CartesianTree() {}
    CartesianTree(const vector<T>& v) :
    par(v.size(), -1), left(v.size(), -1), right(v.size(), -1) {
        vector<int> st(v.size(), 0);
        root = 0;
        int top = 0;
        for (int i = 1; i < v.size(); ++i) {
            if (v[st[top]] > v[i]) {
                while (top >= 1 && v[st[top - 1]] > v[i]) --top;
                left[i] = st[top];
                par[left[i]] = i;
                if (top == 0) {
                    root = i;
                } else {
                    par[i] = st[top - 1];
                    right[par[i]] = i;
                }
                st[top] = i;
            } else {
                par[i] = st[top];
                right[par[i]] = i;
                st[++top] = i;
            }
        }
    }
};