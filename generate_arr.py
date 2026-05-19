import random
import struct
import matplotlib.pyplot as plt

def main():
    num_points = 300
    n_clusters = 5  # まとまり(クラスタ)の数。お好みで変更可能です。
    filename = "points.bin"
    
    x_coords = []
    y_coords = []
    
    # n個のまとまりの中心点をランダムに決定
    centers = []
    for _ in range(n_clusters):
        cx = random.uniform(30, 270)
        cy = random.uniform(30, 270)
        centers.append((cx, cy))
    
    # 生成してバイナリファイルに書き込む
    with open(filename, 'wb') as f:
        for _ in range(num_points):
            # どのまとまりに属するかをランダムに選択
            cx, cy = random.choice(centers)
            
            while True:
                # 正規分布（ガウス分布）で中心点の周辺に点を生成 (標準偏差を35として広げています)
                x = random.gauss(cx, 15)
                y = random.gauss(cy, 15)
                
                # 0 < x < 300, 0 < y < 300 の範囲に収まっているか確認
                if 0 < x < 300 and 0 < y < 300:
                    break
            
            x_coords.append(x)
            y_coords.append(y)
            
            # 64bit float(d)としてパック (x, y合わせて128bit)
            data = struct.pack('dd', x, y)
            f.write(data)
            
    print(f"{num_points}個のペア({n_clusters}個のまとまり)を {filename} に書き込みました。")
    
    # matplotlibで描画
    plt.figure(figsize=(6, 6))
    plt.scatter(x_coords, y_coords, color='blue', s=10, alpha=0.7)
    
    # (オプション) 中心点も赤色で表示するとわかりやすいので表示しています
    center_x = [c[0] for c in centers]
    center_y = [c[1] for c in centers]
    plt.scatter(center_x, center_y, color='red', marker='x', s=50, label='Centers')
    
    plt.xlim(0, 300)
    plt.ylim(0, 300)
    plt.xlabel('X')
    plt.ylabel('Y')
    plt.title(f'300 Random Points in {n_clusters} Clusters (0 < x, y < 300)')
    plt.legend()
    plt.grid(True)
    
    # 画像ファイルとしても保存しておきます
    plt.savefig('points.png')
    print("グラフを points.png として保存し、表示します。")
    
    plt.show()

if __name__ == "__main__":
    main()
