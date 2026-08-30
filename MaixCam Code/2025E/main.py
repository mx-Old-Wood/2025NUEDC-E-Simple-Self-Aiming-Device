from maix import camera, display, image, nn, app, time, pinmap, uart    
disp = display.Display()  
img = image.Image(disp.width(), disp.height())  
msg = "Loading ..."  
size = image.string_size(msg, scale = 1.5, thickness=2)  
img.draw_string((img.width() - size.width()) // 2, (img.height() - size.height()) // 2, msg, scale=1.5, thickness=2)  
disp.show(img)  

import cv2  
import numpy as np  
import os  

# 串口设置（新增标志位，第5位为检测状态：1=检测到，0=未检测到）    
arry = [0xa3, 0, 0, 0,0,0,0xb3]  # 调整为7元素数组，最后一位为状态标志          
pinmap.set_pin_function("A18", "UART1_RX")          
pinmap.set_pin_function("A19", "UART1_TX")          
SERIAL_DEVICE = "/dev/ttyS1"          
serial = uart.UART(SERIAL_DEVICE, 115200)    

DEBUG=False  
PRINT_TIME = False  
debug_draw_err_line = False  
debug_draw_err_msg = False  
debug_draw_circle = False  
debug_draw_rect = False  
debug_show_hires = False  

################################ config #########################################  

# DEBUG=True                 # 打开调试模式，取消注释即可  
# PRINT_TIME = True          # 打印每一步消耗的时间，取消注释即可  
debug_draw_err_line = True   # 画出圆心和画面中心的误差线，需要消耗1ms左右时间  
# debug_draw_err_msg = True    # 画出圆心和画面中心的误差值和 FPS 信息，需要消耗7ms左右时间，慎用  
debug_draw_circle = True       # 画出圆圈，实际是画点，需要再打开变量, debug 模式都会画，耗费时间比较多，慎用  
# debug_draw_rect = True         # 画出矩形框  
debug_show_hires = True        # 显示结果在高分辨率图上，而不是小分辨率图上， 开启了 hires_mode 才生效  

# 双模型融合参数  
use_dual_model = True           # 是否启用双模型融合  
model_switch_threshold = 0.3    # 主模型置信度阈值，低于此值时使用备用模型  
fusion_mode = "fallback" # 融合模式: "best_confidence", "weighted_average", "fallback"  

crop_padding = 12            # 裁切图时的外扩距离  
rect_min_limit = 12          # 找到的大黑边框四个点最小距离  
std_from_white_rect = True   # 裁切标准图是裁切自A4纸内部白色部分  
circle_num_points = 50       # 生成的第三个圆圈的点数量  
std_res = [int(29.7 / 21 * 80), 80]        # 找中心点和圆圈的分辨率  
hires_mode = True           # 高分辨模式  
high_res = 448               # 高分辨率模式宽高  
model_path = "/root/models/model_3356.mud" # 检测黑框模型路径  
model_path_th = "model_230613.mud"          # 备用模型路径

find_circle = False          # 是否继续找圆  
cam_buff_num = 1             # 摄像头缓冲  
find_laser = False           # 找激光点  

auto_awb = True                            # 自动白平衡  
awb_gain = [0.134, 0.0625, 0.0625, 0.1139]  # 手动白平衡  
contrast = 80                               # 对比度  

###################################################################################  

if not os.path.exists(model_path_th):  
    model_path_th1 = "model/model_3356_th.mud"  
    if not os.path.exists(model_path_th1):  
        print(f"load backup model failed, using main model for both: {model_path_th}")  
        model_path_th = model_path  # 如果备用模型不存在，使用主模型  
    else:  
        model_path_th = model_path_th1  

if not os.path.exists(model_path):  
    model_path1 = "model/model_3356.mud"  
    if not os.path.exists(model_path1):  
        print(f"load model failed, please put model in {model_path}, or {os.path.getcwd()}/{model_path1}")  
    model_path = model_path1  

# 初始化两个检测器  
detector = nn.YOLOv5(model=model_path, dual_buff = True)  
detector_th = nn.YOLOv5(model=model_path_th, dual_buff = True)  

# 初始化摄像头  
if hires_mode:  
    cam = camera.Camera(high_res, high_res, detector.input_format(), buff_num=cam_buff_num)  
else:  
    cam = camera.Camera(detector.input_width(), detector.input_height(), detector.input_format(), buff_num=cam_buff_num)  
if not auto_awb:  
    cam.awb_mode(camera.AwbMode.Manual)  
    cam.set_wb_gain(awb_gain)  
cam.constrast(contrast)  

def fuse_detections(objs1, objs2, mode="best_confidence"):  
    """  
    融合两个模型的检测结果，返回(最佳检测对象列表, 模型来源)  
    mode: "best_confidence" - 选择置信度最高的  
          "weighted_average" - 加权平均  
          "fallback" - 主模型优先，失败时用备用模型  
    """  
    if mode == "fallback":  
        if len(objs1) > 0:  
            return (objs1, "main")  
        else:  
            return (objs2, "backup")  
      
    elif mode == "best_confidence":  
        all_objs = []  
        # 合并所有检测结果，存储为(模型来源, 检测对象)  
        for obj in objs1:  
            all_objs.append(("main", obj))  
        for obj in objs2:  
            all_objs.append(("backup", obj))  
          
        if not all_objs:  
            return ([], None)  
          
        # 按置信度排序，返回最佳结果  
        all_objs.sort(key=lambda x: x[1].score, reverse=True)  
        best_model, best_obj = all_objs[0]  
        return ([best_obj], best_model)  
      
    elif mode == "weighted_average":  
        # 简化版加权平均，选择面积最大的作为基准  
        if len(objs1) == 0:  
            return (objs2, "backup")  
        if len(objs2) == 0:  
            return (objs1, "main")  
          
        # 找到两个模型中面积最大的检测框  
        max_obj1 = max(objs1, key=lambda x: x.w * x.h) if objs1 else None  
        max_obj2 = max(objs2, key=lambda x: x.w * x.h) if objs2 else None  
          
        if max_obj1 and max_obj2:  
            # 加权融合坐标（基于置信度）  
            w1 = max_obj1.score  
            w2 = max_obj2.score  
            total_w = w1 + w2  
              
            if total_w > 0:  
                # 创建一个新的检测结果字典，而不是修改原始对象  
                # 这里我们选择置信度更高的对象作为基础  
                if w1 > w2:  
                    base_obj = max_obj1  
                    source = "main"  
                else:  
                    base_obj = max_obj2  
                    source = "backup"
                    
                # 创建一个新的对象（复制属性）
                # 注意：这里我们创建一个简单对象，只包含需要的属性
                class FusedObject:
                    def __init__(self, base_obj):
                        self.x = base_obj.x
                        self.y = base_obj.y
                        self.w = base_obj.w
                        self.h = base_obj.h
                        self.score = base_obj.score
                        self.class_id = base_obj.class_id
                
                fused_obj = FusedObject(base_obj)
                # 应用加权平均
                fused_obj.x = int((max_obj1.x * w1 + max_obj2.x * w2) / total_w)
                fused_obj.y = int((max_obj1.y * w1 + max_obj2.y * w2) / total_w)
                fused_obj.w = int((max_obj1.w * w1 + max_obj2.w * w2) / total_w)
                fused_obj.h = int((max_obj1.h * w1 + max_obj2.h * w2) / total_w)
                fused_obj.score = max(max_obj1.score, max_obj2.score)
                
                return ([fused_obj], "fused")  
          
        return (objs1, "main") if len(objs1) > 0 else (objs2, "backup")  
      
    return (objs1, "main")

def find_laser_point(img, original_img):
    '''查找激光点的算法'''
    # 这里需要调阈值
    ths = [[0, 100, -128, 127, -128, -18]]
    blobs = img.find_blobs(ths, x_stride=2, y_stride=2)
    max_s = 0
    max_b = None
    for b in blobs:
        s = b.w() * b.h()
        if s > max_s:
            max_s = s
            max_b = b
    if DEBUG and max_b:
        original_img.draw_rect(max_b.x(), max_b.y(), max_b.w(), max_b.h(), image.COLOR_GREEN)
    return max_b

err_center = [0, 0] # 距离中心的误差
center_pos = [cam.width() // 2, cam.height() // 2] # 画面的中心
last_center = center_pos # 上一次检测到的圆心距离
last_center_small = [detector.input_width(), detector.input_height()] # 高清模式时，在小图的中心坐标
current_model_source = None  # 当前使用的模型来源
while not app.need_exit():
    img = cam.read()
    # AI 检测外框
    if hires_mode:  
        img_ai = img.resize(detector.input_width(), detector.input_height())  
    else:  
        img_ai = img # new copy  
    
    # 双模型检测  
    if use_dual_model:  
        # 同时使用两个模型进行检测  
        objs1 = detector.detect(img_ai, conf_th=0.5, iou_th=0.45)  
        objs2 = detector_th.detect(img_ai, conf_th=0.4, iou_th=0.45)  # 备用模型使用稍低阈值  
        
        # 融合检测结果，返回(检测对象列表, 模型来源)
        objs, current_model_source = fuse_detections(objs1, objs2, fusion_mode)  
        
        # 显示使用的模型信息  
        if len(objs) > 0 and current_model_source and DEBUG:  
            model_info = f"Model: {current_model_source}"  
            img.draw_string(10, 90, model_info, image.COLOR_YELLOW, scale=1.0)  
    else:  
        # 单模型检测（原逻辑）  
        objs = detector.detect(img_ai, conf_th=0.5, iou_th=0.45)
        current_model_source = "main"

    max_idx = -1
    max_s = 0
    for i, obj in enumerate(objs):
        s = obj.w * obj.h
        if s > max_s:
            max_s = s
            max_idx = i

    if max_idx >= 0:
        arry[5] = 1
        obj = objs[max_idx]
        # 计算原图中矩形框的坐标和长宽（核心修改：转换AI检测框到原图）
        img_ai_scale = [img.width() / img_ai.width(), img.height() / img_ai.height()]  # 缩放比例
        orig_w = int(obj.w * img_ai_scale[0])  # 原图宽度
        orig_h = int(obj.h * img_ai_scale[1])  # 原图高度
        arry[3] = int(orig_w / 2)
        arry[4] = int(orig_h / 2)

        w = obj.w + crop_padding * 2
        h = obj.h + crop_padding * 2
        w = w + 1 if w % 2 != 0 else w
        h = h + 1 if h % 2 != 0 else h
        x = obj.x - crop_padding
        y = obj.y - crop_padding
        if x < 0:
            w += x
            x = 0
        if y < 0:
            h += y
            y = 0
        if x + w > img_ai.width():
            w = img_ai.width() - x
        if y + h > img_ai.height():
            h = img_ai.height() - y
        crop_ai = img_ai.crop(x, y, w, h)
        crop_ai_rect = [x, y, w, h]
        
        img_ai_scale = [img.width() / img_ai.width(), img.height() / img_ai.height()]
        crop_rect = [int(obj.x * img_ai_scale[0]), int(obj.y * img_ai_scale[1]), 
                    int(obj.w * img_ai_scale[0]), int(h * img_ai_scale[0])]
        img_cv = image.image2cv(img, False, False)
        crop_ai_cv = image.image2cv(crop_ai, False, False)

        gray = crop_ai.to_format(image.Format.FMT_GRAYSCALE)
        gray_cv = image.image2cv(gray, False, False)

        # 自适应二值化
        binary = cv2.adaptiveThreshold(gray_cv, 255,
                       cv2.ADAPTIVE_THRESH_MEAN_C,
                       cv2.THRESH_BINARY_INV, 27, 31)

        if std_from_white_rect:
            # 执行洪泛填充找出内白色轮廓
            h, w = binary.shape[:2]
            mask = np.zeros((h + 2, w + 2), np.uint8)
            # 设置种子点（左上角和右下角）
            seed_point = (2, 2)
            seed_point2 = (w - 2, h - 2)
            # 设置填充值（白色 255）
            fill_value = 255
            # 执行洪泛填充
            cv2.floodFill(binary, mask, seed_point, fill_value, loDiff=5, upDiff=5, flags=4)
            cv2.floodFill(binary, mask, seed_point2, fill_value, loDiff=5, upDiff=5, flags=4)
            binary = cv2.bitwise_not(binary)

        # 查找轮廓4个角点
        approx = None
        contours, _ = cv2.findContours(binary, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
        if len(contours) > 0:
            # 筛选出最大的轮廓
            largest_contour = max(contours, key=cv2.contourArea)
            # 近似多边形
            epsilon = 0.02 * cv2.arcLength(largest_contour, True)
            approx = cv2.approxPolyDP(largest_contour, epsilon, True)
            # 如果找到的是一个四边形
            if len(approx) == 4:
                # 获取矩形四个角点并排序
                corners = approx.reshape((4, 2))
                rect = np.zeros((4, 2), dtype="float32")
                s = corners.sum(axis=1)
                rect[0] = corners[np.argmin(s)] # 左上
                rect[2] = corners[np.argmax(s)] # 右下
                diff = np.diff(corners, axis=1) # y - x
                rect[3] = corners[np.argmax(diff)] # 左下
                rect[1] = corners[np.argmin(diff)] # 右上
                minW = min(rect[1][0] - rect[0][0], rect[2][0] - rect[3][0])
                minH = min(rect[3][1] - rect[0][1], rect[2][1] - rect[1][1])
                if minH > rect_min_limit and minW > rect_min_limit:

                    maxWidth = std_res[0]
                    maxHeight = std_res[1]

                    # rect 映射到大图
                    rect[:, 0] += crop_ai_rect[0]
                    rect[:, 1] += crop_ai_rect[1]
                    rect[:, 0] *= img_ai_scale[0]
                    rect[:, 1] *= img_ai_scale[1]
                    # 透视变换
                    dst = np.array([
                        [0, 0],
                        [maxWidth - 1, 0],
                        [maxWidth - 1, maxHeight - 1],
                        [0, maxHeight - 1]], dtype="float32")
                    M = cv2.getPerspectiveTransform(rect, dst)
                    M_inv = np.linalg.inv(M)
                    img_std_cv = cv2.warpPerspective(img_cv, M, (maxWidth, maxHeight))
                    img_std = image.cv2image(img_std_cv, False, False)

                    if std_from_white_rect:
                        circle_dist = int(img_std.height() * 0.1149425287356322)
                    else:
                        circle_dist = img_std.height() * 0.09523809523809523
                    if circle_dist > 0:
                        center = [img_std.width() // 2, img_std.height() // 2]
                        # 是否找圆和圆心
                        center_new = None
                        if find_circle:
                            img_std_gray_cv = cv2.cvtColor(img_std_cv, cv2.COLOR_RGB2GRAY)
                            w = h = int(circle_dist * 3)
                            roi = [center[0] - w // 2, center[1] - h // 2, w, h]
                            img_small_circle_cv = img_std_gray_cv[roi[1]:roi[1] + roi[3], roi[0]:roi[0]+roi[2]]
                            if DEBUG:
                                img_small_circle = image.cv2image(img_small_circle_cv, False, False)
                                img.draw_image(crop_ai.width(), img_std.height(), img_small_circle)

                            # 用霍夫变换找圆
                            circles = cv2.HoughCircles(img_small_circle_cv, cv2.HOUGH_GRADIENT, dp=1.2,
                                                    minDist=roi[2] // 2,
                                                    param1=100, param2=20,
                                                    minRadius=roi[2] // 4, maxRadius=roi[2] // 2)
                            # 把找圆范围画出来
                            if DEBUG:
                                img_std.draw_rect(roi[0], roi[1], roi[2], roi[3], image.COLOR_ORANGE)
                                cv2.circle(img_std_cv, center, 1, (0, 255, 0), -1)
                            # 若检测到圆，得到中心和半径
                            circle_dist_new = 0
                            if circles is not None:
                                circles = np.uint16(np.around(circles))
                                for c in circles[0, :]:
                                    center_new = (c[0] + roi[0], c[1] + roi[1])  # 圆心坐标偏移回原图
                                    circle_dist_new = c[2]
                                    if DEBUG:
                                        cv2.circle(img_std_cv, center_new, circle_dist_new, (0, 255, 0), 1)
                                        cv2.circle(img_std_cv, center_new, 1, (0, 0, 255), 3)  # 圆心
                                    break
                            if center_new:
                                # 更新圆环中心和圆环间距离
                                center = center_new
                                circle_dist = circle_dist_new

                        if (not find_circle) or (center_new):
                            # 原图画圆中心
                            std_center_points = np.array([[center]], dtype=np.float32)
                            original_center_point = cv2.perspectiveTransform(std_center_points, M_inv)[0][0].astype(np.int32).tolist()
                            err_center = [
                                original_center_point[0] - center_pos[0],
                                original_center_point[1] - center_pos[1],
                            ]
                            arry[1] = int(original_center_point[0] / 2)
                            arry[2] = int(original_center_point[1] / 2)
                            last_center = original_center_point
                            last_center_small = [int(last_center[0] / img_ai_scale[0]), int(last_center[1] / img_ai_scale[1])]
                            # 原图画圆
                            radius = circle_dist * 3 # 第三个圈的半径
                            # 构造圆上的轮廓点
                            angles = np.linspace(0, 2 * np.pi, circle_num_points, endpoint=False)
                            cos_vals = np.cos(angles)
                            sin_vals = np.sin(angles)

                            # 向量方式生成所有点
                            x = center[0] + radius * cos_vals
                            y = center[1] + radius * sin_vals
                            circle_pts = np.stack((x, y), axis=1).astype(np.float32)
                            circle_pts = circle_pts[np.newaxis, :, :]

                            # 反变换回原图
                            orig_circle_pts = cv2.perspectiveTransform(circle_pts, M_inv)

                            # 找激光点
                            original_lasert_point = None
                            if find_laser:
                                laser_point = find_laser_point(img_std, img if DEBUG else img_ai)
                                if laser_point:
                                    # 原图坐标
                                    points = np.array([[[laser_point.x(), laser_point.y()]]], dtype=np.float32)
                                    original_lasert_point = cv2.perspectiveTransform(points, M_inv)[0][0]
                            # 画在大图上
                            if DEBUG or debug_show_hires:
                                img.draw_circle(original_center_point[0], original_center_point[1], 4, image.COLOR_RED, thickness=-1)
                                pts = np.round(orig_circle_pts[0]).astype(np.int32)
                                cv2.polylines(img_cv, [pts], isClosed=True, color=(0, 0, 255), thickness=1)
                                if original_lasert_point is not None:
                                    img.draw_circle(original_lasert_point[0], original_lasert_point[1], 3, image.COLOR_GREEN, thickness=1)
                            else:
                                center_ai = [int(original_center_point[0] * img_ai_scale[0]), int(original_center_point[1] * img_ai_scale[1])]
                                img_ai.draw_circle(center_ai[0], center_ai[1], 2, image.COLOR_RED, thickness=-1)
                                pts = orig_circle_pts[0]

                                scaled_pts = (pts * img_ai_scale).astype(np.int32)
                                points = scaled_pts.reshape(-1).tolist()
                                if debug_draw_circle:
                                    img_ai.draw_keypoints(points, image.COLOR_RED, 1, line_thickness=1)
                                if original_lasert_point is not None:
                                    img_ai.draw_circle(original_lasert_point[0], original_lasert_point[1], 3, image.COLOR_GREEN, thickness=1)
                        if DEBUG:
                            img.draw_image(crop_ai.width(), 0, img_std)
                    else:
                        print("detected circle too small", img_std.width(), img_std.height())
                else:
                    print(minW, minH, "rect not valid")

        # 绘制路径
        if approx is not None:
            cv2.drawContours(crop_ai_cv, [approx], -1, (255, 255, 255), 1)
        if DEBUG:
            img.draw_image(0, 0, crop_ai)
            img2 = image.cv2image(binary, False, False)
            img.draw_image(0, crop_ai.height(), img2)

        if debug_draw_rect:
            img.draw_rect(crop_rect[0], crop_rect[1], crop_rect[2], crop_rect[3], color = image.COLOR_RED, thickness=2)
    else:
        arry[5] = 0

    if DEBUG or debug_show_hires:
        if debug_draw_err_line:
            img.draw_line(center_pos[0], center_pos[1], last_center[0], last_center[1], image.COLOR_RED, thickness=3)
        if debug_draw_err_msg:
            img.draw_string(2, img.height() - 32, f"err: {err_center[0]:5.1f}, {err_center[1]:5.1f}, fps: {time.fps():2.0f}", image.COLOR_RED, scale=1.5, thickness=2)
        disp.show(img)
    else:
        if debug_draw_err_line:
            img_ai.draw_line(center_pos[0], center_pos[1], last_center_small[0], last_center_small[1], image.COLOR_RED, thickness=3)
        if debug_draw_err_msg:
            img_ai.draw_string(2, img.height() - 32, f"err: {err_center[0]:5.1f}, {err_center[1]:5.1f}, fps: {time.fps():2.0f}", image.COLOR_RED, scale=1.5, thickness=2)
        disp.show(img_ai)
    
    serial.write(bytes(arry))
