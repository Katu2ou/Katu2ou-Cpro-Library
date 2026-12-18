/*
  <実行時間の測定 | clock と steady_clock>
    プログラムが使った CPU 時間と，待ち時間を含めた経過時間を測るための独立した 2 つの例．
    両方で start を宣言するため，用途に合う方を関数内に貼り，開始と終了の間に処理を書く．

    [使い方]
      clock() はプロセスが消費した CPU 時間をクロック単位で返す．
        差を CLOCKS_PER_SEC で割ると秒．下の time はミリ秒，cout に出している値は秒．
      chrono::steady_clock::now() は単調に進む時計の時刻を返す．
        duration<double>(now-start).count() は経過秒数を double で返す．時間制限の管理に使える．

    [使用例]
      auto start = chrono::steady_clock::now();
      // ここに測りたい処理を書く
      double elapsed = chrono::duration<double>(chrono::steady_clock::now() - start).count();

    [計算量・制約]
      <ctime> または <chrono> を使用．時刻の取得と差分の計算は 1 回 O(1)．
      短い処理を測るときは複数回繰り返し，合計時間を実行回数で割る．
*/

/* 時間測定 */
// time(簡易版)
    double time=0.0;
        clock_t start = clock();
        clock_t end = clock();
    time= static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000.0;
    cout<<(double)(end - start) / CLOCKS_PER_SEC << endl;

// Chronoを用いた方法
    auto start = chrono::steady_clock::now(); //時間計測の開始
    auto now = std::chrono::steady_clock::now(); //現在時刻と開始時刻の差を測定
    double elapsed = std::chrono::duration<double>(now - start).count(); //時間をdouble型で取得

