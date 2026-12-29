Tiny Rubyの実行方法

Tiny Rubyは、Ruby言語を思い切り簡略化した言語です。
詳細については次を御覧ください。

デカルト言語によるコンパイラ言語の作成: Tiny Rubyコンパイラの作成
http://sourceforge.jp/projects/descartes/wiki/FrontPage

実行方法

1. デカルト言語の引数にtinyrubyのプログラムとコンパイルする
  Rubyソースを指定します。
  使用している環境のコードに合わせて、tinyruby-sjis, tinyruby-utf8,
  tinyruby-eucのいずれかを使ってください。

　以下の例では、Rubyのソースとして、trb1.rbを例題として使います。

   $ descartes tinyruby-utf8 trb1.rb

2. ソースに指定したRubyソースの拡張子をcに変換したC言語のソースが
  出力されているはずです。
   それを、Cコンパイラでコンパイルします。

   $ gcc trb1.c -o trb1
   
3. 出来上がったプログラムを実行してみてください。

   $ ./trb1


