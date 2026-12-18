必要なライブラリ　
アセット導入の説明


DirectXTex  d3dx12ライブラリの導入
https://github.com/Microsoft/DirectXTex　

上記のurlからzipファイルをダウンロードまたはgit cloneしてください
私はzipファイルで行いました。回答したファイルのフォルダの中にあるソリューションファイル(DirectXTex_Desktop_????_Win10.slnx)
選択します。?にはそのときに使用しているvisual studioのバージョンによって変化します。
私は2022を使用していたため(DirectXTex_Desktop_2022_Win10.slnx)でした。

ソリューションプラットフォーム x64 
ソリューション構成　Debug 　にしてビルドしてください。

pathの設定
c++ / cの追加のインクルードディレクトリの設定
DirectXTexフォルダの中のDirectTexディレクトリを追加　C:\dev\DirectXTex\DirectXTex　
DirectXTexフォルダの中のCommonディレクトリを追加　例　私の場合　C:\dev\DirectXTex\Common　


ライブラリリンクの設定
2022はvisual studioのバージョン、x64はソリューションプラットフォーム、Debugはソリューション構成名
上記の設定のディレクトリを追加してください。例は以下に示す
ライブラリディレクトリを追加する例　C:\dev\DirectXTex\DirectXTex\Bin\Desktop_2022_Win10\x64\Debug



