/*
  <実数列の畳み込み | 複素 FFT>
    実数係数多項式の積を，次数の小さい順に並べた係数列として求める．

    [使い方]
      convolution_double(a,b) は空でない 2 本の const vector<double>& を受け取る．
      長さ n+m-1 の vector<double> を返す．第 k 成分は i+j=k を満たす a[i]*b[j] の総和．
      入力は変更せず，内部で必要な長さの 2 冪まで 0 を補う．
      fft(v,invert) は長さが 2 冪の vector<cd> を直接変換する．cd は complex<double>．
        false で順変換，true で逆変換を行い，逆変換では要素数で割る．返り値は void．

    [使用例]
      auto c = convolution_double({1.0, 2.0}, {3.0, 4.0});
      long long mid = llround(c[1]);  // (1+2x)(3+4x) の x の係数は 10

    [計算量・制約]
      N を n+m-1 以上の最小の 2 冪として時間 O(N log N)，追加空間 O(N)．
      浮動小数点の誤差を含む．整数への丸めが正しいのは誤差が 0.5 未満のとき．
      complex，vector，三角関数と M_PI が使える環境を用意する．

    [作成] ChatGPT
*/

typedef complex<double> cd;

// FFT の実装（反転処理を含む）
void fft(vector<cd>& a, bool invert) {
    int n = a.size();
    // ビット逆順並び替え
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j -= bit;
        j += bit;
        if (i < j)
            swap(a[i], a[j]);
    }

    // 長さ len ごとに DFT を行う
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * M_PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i + j];
                cd v = a[i + j + len / 2] * w;
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                w *= wlen;
            }
        }
    }
    // 逆変換の際は各要素を n で割る
    if (invert) {
        for (cd &x : a)
            x /= n;
    }
}

// 畳み込み（畳み込み結果のサイズは a.size() + b.size() - 1）
vector<double> convolution_double(const vector<double>& a, const vector<double>& b) {
    int n = 1;
    while (n < (int)a.size() + (int)b.size() - 1)
        n <<= 1;
    vector<cd> fa(n), fb(n);
    
    // 入力配列を複素数配列に変換（実部に値を入れる）
    for (size_t i = 0; i < a.size(); i++)
        fa[i] = a[i];
    for (size_t i = 0; i < b.size(); i++)
        fb[i] = b[i];
    
    // FFT を実施
    fft(fa, false);
    fft(fb, false);
    
    // 点ごとの積
    for (int i = 0; i < n; i++)
        fa[i] *= fb[i];
    
    // 逆 FFT で元の空間に戻す
    fft(fa, true);
    
    // 実部を結果として取得（丸め誤差がある場合は適宜丸める）
    vector<double> result(n);
    for (int i = 0; i < n; i++)
        result[i] = fa[i].real();
    
    // 実際の畳み込み結果はサイズ a.size() + b.size() - 1
    result.resize(a.size() + b.size() - 1);
    return result;
}