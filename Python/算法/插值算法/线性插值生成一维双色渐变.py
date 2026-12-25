from PIL import Image

def array(w, h):
    return [[0] * w for _ in range(h)] #生成二维数组

def lerf(w, y0, y1):
    return int(y0 * (1 - w) + y1 * w) #线性插值算法

def generate(leftcolor, rightcolor, width=500, height=100):
    r1, g1, b1 = leftcolor
    r2, g2, b2 = rightcolor #将输入RGB拆分为三通道
    
    r_arr, g_arr, b_arr = array(width, height), array(width, height), array(width, height)

    for x in range(width):
        ratio = x / (width - 1) #权重
        r = lerf(ratio, r1, r2)
        g = lerf(ratio, g1, g2)
        b = lerf(ratio, b1, b2) #分别对R、G、B进行线性插值
        for y in range(height):
            r_arr[y][x] = r
            g_arr[y][x] = g
            b_arr[y][x] = b #将插值结果填入像素对应的二维数组中
    
    img = Image.new('RGB', (width, height))
    img.putdata([(r_arr[y][x], g_arr[y][x], b_arr[y][x]) for y in range(height) for x in range(width)]) #将三通道合并为RGB图像
    return img

def main():
    leftcolor = (255, 0, 128)
    rightcolor = (0, 128, 255)
    img = generate(leftcolor, rightcolor)
    img.save('test.png')
    img.show()

if __name__ == '__main__':
    main()
