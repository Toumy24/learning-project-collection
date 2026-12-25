import numpy as np
import matplotlib.pyplot as plt
plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

# ================= 参数配置 =================
GRID_SIZE = 1.0               # 网格间距
NOISE_SCALE = 1.0             
RANDOM_SEED = 47              
RESOLUTION = 1000              

# ================= 网格生成 =================
np.random.seed(RANDOM_SEED)
x_min, x_max = 0, 10
y_min, y_max = 0, 10

x_grid = np.arange(x_min, x_max + GRID_SIZE, GRID_SIZE)
y_grid = np.arange(y_min, y_max + GRID_SIZE, GRID_SIZE)
grid_X, grid_Y = np.meshgrid(x_grid, y_grid, indexing='ij')
noise_grid = np.random.uniform(-1.0, 1.0, size=(len(x_grid), len(y_grid)))

# ================= 改进插值函数 =================
def smoothstep(t):
    """三阶平滑过渡函数 (替代线性插值)"""
    return t * t * (3.0 - 2.0 * t)

def smooth_interpolation(x, y):
    """基于smoothstep的双维度插值"""
    # 计算基准索引
    x_idx = np.clip(np.floor(x/GRID_SIZE).astype(int), 0, len(x_grid)-2)
    y_idx = np.clip(np.floor(y/GRID_SIZE).astype(int), 0, len(y_grid)-2)
    
    # 获取四个控制点
    n00 = noise_grid[x_idx,     y_idx]
    n01 = noise_grid[x_idx,     y_idx+1]
    n10 = noise_grid[x_idx+1,   y_idx]
    n11 = noise_grid[x_idx+1,   y_idx+1]
    
    # 计算标准化坐标并应用smoothstep
    tx = smoothstep((x - x_grid[x_idx]) / GRID_SIZE)  # 关键修改点
    ty = smoothstep((y - y_grid[y_idx]) / GRID_SIZE)  # 关键修改点
    
    # 双线性插值公式保持不变
    return (1 - tx) * (1 - ty) * n00 + (1 - tx) * ty * n01 + tx * (1 - ty) * n10 + tx * ty * n11

# ================= 生成与可视化 =================
x_plot = np.linspace(x_min, x_max, RESOLUTION)
y_plot = np.linspace(y_min, y_max, RESOLUTION)
X, Y = np.meshgrid(x_plot, y_plot)

noise_field = smooth_interpolation(X, Y) * NOISE_SCALE  # 使用新插值函数

plt.figure(figsize=(12, 10))
heatmap = plt.pcolormesh(X, Y, noise_field, 
                       shading='auto', 
                       cmap='viridis',
                       vmin=-NOISE_SCALE, 
                       vmax=NOISE_SCALE)
plt.colorbar(heatmap, label='噪声强度')
plt.scatter(grid_X, grid_Y, c='red', s=40, edgecolors='white', linewidth=1)
plt.title('二维值噪声', fontsize=14)
plt.xlabel('X轴', fontsize=12)
plt.ylabel('Y轴', fontsize=12)
plt.tight_layout()
plt.show()
