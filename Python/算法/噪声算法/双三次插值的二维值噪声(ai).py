import numpy as np
import matplotlib.pyplot as plt

plt.rcParams['font.sans-serif'] = ['SimHei']
plt.rcParams['axes.unicode_minus'] = False

# ================= 参数配置 =================
GRID_SIZE = 1.0
NOISE_SCALE = 1.0
RANDOM_SEED = 4
RESOLUTION = 1000

# ================= 网格生成（周期填充） =================
np.random.seed(RANDOM_SEED)
x_min, x_max = 0, 10
y_min, y_max = 0, 10

# 基础网格（包含扩展区域）
x_grid = np.arange(x_min-2*GRID_SIZE, x_max + 3*GRID_SIZE, GRID_SIZE)
y_grid = np.arange(y_min-2*GRID_SIZE, y_max + 3*GRID_SIZE, GRID_SIZE)
noise_grid = np.random.uniform(-1.0, 1.0, (len(x_grid), len(y_grid)))

# ================= 精确双三次插值 =================
def cubic_kernel(t):
    abs_t = np.abs(t)
    cond1 = (abs_t <= 1)
    cond2 = (abs_t > 1) & (abs_t < 2)
    
    result = np.zeros_like(t)
    result[cond1] = 1.0*abs_t[cond1]**3 - 2.0*abs_t[cond1]**2 + 1.0
    result[cond2] = -1.0*abs_t[cond2]**3 + 5.0*abs_t[cond2]**2 - 8.0*abs_t[cond2] + 4.0
    return result

def corrected_bicubic(x, y):
    # 转换为网格坐标（修复偏移计算）
    xi = np.floor((x - x_min) / GRID_SIZE).astype(int)
    yj = np.floor((y - y_min) / GRID_SIZE).astype(int)
    
    # 限制索引范围（考虑4x4邻域）
    xi = np.clip(xi, 0, len(x_grid)-4)
    yj = np.clip(yj, 0, len(y_grid)-4)
    
    # 计算局部坐标偏移（严格在[0,1)）
    dx = (x - x_min - xi*GRID_SIZE) / GRID_SIZE
    dy = (y - y_min - yj*GRID_SIZE) / GRID_SIZE
    dx = np.clip(dx, 0, 1-1e-6)
    dy = np.clip(dy, 0, 1-1e-6)
    
    # 计算权重
    tx = 1.0 - dx
    ty = 1.0 - dy
    wx = cubic_kernel(tx[:, None] + np.arange(-1, 3))  # shape (N,4)
    wy = cubic_kernel(ty[:, None] + np.arange(-1, 3))  # shape (N,4)
    
    # 提取4x4邻域
    i_indices = xi[:, None] + np.arange(4)  # shape (N,4)
    j_indices = yj[:, None] + np.arange(4)  # shape (N,4)
    patches = noise_grid[i_indices[:, :, None], j_indices[:, None, :]]  # shape (N,4,4)
    
    # 爱因斯坦求和
    return np.einsum('...i,...j,...ij->...', wx, wy, patches)
# ================= 生成与可视化 =================
x = np.linspace(x_min, x_max, RESOLUTION)
y = np.linspace(y_min, y_max, RESOLUTION)
X, Y = np.meshgrid(x, y)

noise_field = corrected_bicubic(X.ravel(), Y.ravel()).reshape(X.shape) * NOISE_SCALE

plt.figure(figsize=(12, 10))
plt.pcolormesh(X, Y, noise_field, 
             shading='auto', 
             cmap='viridis',
             vmin=-NOISE_SCALE,
             vmax=NOISE_SCALE)
plt.colorbar(label='噪声强度')
plt.title('双三次二维值噪声', fontsize=14)
plt.show()