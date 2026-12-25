import numpy as np
import matplotlib.pyplot as plt
plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

# ================= 基础参数配置 =================
GRID_SIZE = 5.0               # 网格间距
NOISE_SCALE = 5.0             # 噪声强度
RANDOM_SEED = 47              # 随机种子

# ================= 网格噪声生成 =================
np.random.seed(RANDOM_SEED)
x_min, x_max = 0, 20
grid_points = np.arange(x_min, x_max + GRID_SIZE, GRID_SIZE)
noise_grid = np.random.uniform(low=-1.0, high=1.0, size=len(grid_points))

# ================= 核心算法 =================
def smoothstep(t):
    return 3*t**2 - 2*t**3

def value_noise_1d(x):
    """基础值噪声生成器"""
    # 计算所属网格区间（向量化计算）
    x0 = np.floor(x / GRID_SIZE) * GRID_SIZE
    x1 = x0 + GRID_SIZE
    
    # 获取相邻网格点索引（向量化处理）
    idx0 = np.clip(np.searchsorted(grid_points, x0), 0, len(noise_grid)-1)
    idx1 = np.clip(idx0 + 1, 0, len(noise_grid)-1)
    
    # 向量化插值计算
    t = (x - x0) / GRID_SIZE
    t = smoothstep(t)
    return noise_grid[idx0] * (1 - t) + noise_grid[idx1] * t


# ================= 生成并可视化 =================
x_plot = np.linspace(x_min, x_max, 500)
y_noise = value_noise_1d(x_plot) * NOISE_SCALE  # 应用强度系数

plt.figure(figsize=(14,7))
plt.scatter(grid_points, noise_grid * NOISE_SCALE, 
           c='red', s=100, zorder=5, label='噪声网格点')
plt.plot(x_plot, y_noise, lw=2, label='值噪声')
plt.title('一维值噪声', fontsize=14)
plt.axis('equal')
plt.xlabel('X轴', fontsize=12)
plt.ylabel('噪声强度', fontsize=12)
plt.legend(fontsize=12)
plt.grid(True, alpha=0.4)
plt.tight_layout()
plt.show()