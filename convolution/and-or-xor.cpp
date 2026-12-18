/*
  <ビット演算の畳み込み | AND・OR・XOR>
    長さ N の 2 列から，添字のビット演算結果が k となる全ての組 (i,j) について
    a[i]*b[j] を足した値を c[k] とする．ビットごとの変換後に各成分を掛け，逆変換する．

    [使い方]
      using Conv = Bitwise_convolution<T>;  入力は同じ長さ N の vector<T> を 2 本．
      Conv::and_convolution(a,b)，Conv::or_convolution(a,b)，Conv::xor_convolution(a,b)
        は順に i&j，i|j，i^j を添字とする長さ N の vector<T> を返す．入力は変更しない．

    [使用例]
      using Conv = Bitwise_convolution<int>;
      vector<int> a{1, 2}, b{3, 4};
      auto x = Conv::xor_convolution(a, b);  // {11, 10}
      auto y = Conv::and_convolution(a, b);  // {13, 8}
      auto z = Conv::or_convolution(a, b);   // {3, 18}

    [計算量・制約]
      N は正の 2 冪．不足分は両配列の末尾に 0 を補う．時間 O(N log N)，追加空間 O(N)．
      T は 0, 1, -1 を構成でき，加減乗算が可能な型．中間値の桁あふれにも注意．
      XOR には高速 Walsh–Hadamard 変換を使い，逆変換では size_t の N で割る．剰余体なら N が可逆であること．
      負の結果を含む符号付き整数では除算の際の符号なし変換に注意する．

    [参照] https://sapphire15.hatenablog.com/entry/2021/09/13/114900
*/

template<class T>
class Bitwise_convolution {
    using Vec = std::vector<T>;
    using conv_size_type
    = typename Vec::size_type;

    template<T (*a)(), T (*b)(),
             T (*c)(), T (*d)()>
    static constexpr std::pair<T, T>
    liner_map(const T &x, const T &y) {
        return {a()*x + b()*y, c()*x + d()*y};
    }

    template<std::pair<T, T> 
            (*liner_map)(const T&, const T&)>
    static constexpr Vec 
    kronecker_product(Vec vec) {
        using kp_size_type =
        typename Vec::size_type;

        auto vec_size = vec.size();

        // check vec_size is power of 2
        assert(((vec_size - 1)&vec_size) == 0);
        
        for(kp_size_type i = 1; i < vec_size; i = i << 1) {
            auto mask = ~i;
            for(auto j = i; j < vec_size; j = (j+1)|i) {
                T &a = vec[j&mask];
                T &b = vec[j];
                std::pair<T, T> &&tmp = liner_map(a, b);
                a = tmp.first;
                b = tmp.second;
            }
        }
        return vec;
    }

    static constexpr T conv_zero() { return T(0);  }
    static constexpr T conv_one()  { return T(1);  }
    static constexpr T conv_neg()  { return T(-1); }

    template<class VecType>
    static auto and_map (VecType& vec) { 
        return kronecker_product
               <liner_map
                <conv_one , conv_one ,
                 conv_zero, conv_one >>(vec);
    }
    template<class VecType>
    static auto and_map_inv (VecType& vec) { 
        return kronecker_product
               <liner_map
                <conv_one , conv_neg ,
                 conv_zero, conv_one >>(vec);
    }

    template<class VecType>
    static auto or_map (VecType& vec) { 
        return kronecker_product
               <liner_map
                <conv_one , conv_zero,
                 conv_one , conv_one >>(vec);
    }
    template<class VecType>
    static auto or_map_inv (VecType& vec) { 
        return kronecker_product
               <liner_map
                <conv_one , conv_zero,
                 conv_neg , conv_one >>(vec);
    }

    template<class VecType>
    static auto xor_map (VecType& vec) { 
        return kronecker_product
               <liner_map
                <conv_one , conv_one ,
                 conv_one , conv_neg >>(vec);
    }
    template<class VecType>
    static auto xor_map_inv (VecType& vec) { 
        auto ret = xor_map(vec);
        for(auto &&i : ret) {
            i /= vec.size();
        }
        return ret;
    }

    template<Vec (*Transform)(const Vec&),
             Vec (*Inverse)  (const Vec&)>
    static auto convolution (const Vec &a,
                             const Vec &b) {
        auto vec_size = a.size();
        auto &&transa = Transform(a),
             &&transb = Transform(b);
        for(conv_size_type i = 0; i < vec_size; i++) {
            transa[i] *= transb[i];
        }
        return Inverse(transa);
    }

    public:

    static auto and_convolution(const Vec&a, const Vec&b) {
        return convolution<and_map, and_map_inv>(a, b);
    }
    static auto xor_convolution(const Vec&a, const Vec&b) {
        return convolution<xor_map, xor_map_inv>(a, b);
    }
    static auto or_convolution(const Vec&a, const Vec&b) {
        return convolution<or_map, or_map_inv>(a, b);
    }
};