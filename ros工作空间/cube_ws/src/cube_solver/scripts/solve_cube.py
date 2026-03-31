#!/usr/bin/env python
# -*- coding:utf-8 -*-
import cv2
import rospy
import numpy as np
from numpy import *
import kociemba
import time
import serial
from PIL import Image
from cube_solver.msg import cube_solver_msgs
from socket import *
draw = np.ones((4800, 6400, 3), dtype="uint8") * 255 
#将颜色识别后的数据以魔方展开图的形式画出来，并使用UDP通信发送给手机app 
def drawcolor(get_str):#URFDLB 传入54个字符 
    #strcolor={'U':(0,255,255),'R':(0,255,0),'F':(0,0,255),'D':(255,255,255),'L':(255,191,0),'B':(0,128,255)}  
    #strcolor="URFDLB"  
    draw_str=[]
    #BGR:
    U=(0,255,255)
    R=(0,255,0)
    F=(0,0,255)
    D=(255,255,255)
    L=(255,191,0)
    B=(0,128,255) 
    for key in get_str:#遍历54个字符中每个字符，i为字符
        #def findstr(get_str):  
        #for get_str[i] in range(6):
        #for key in strcolor:
        if key=='U':
            draw_str.append(U)
        elif key=='R':
            draw_str.append(R)
        elif key=='F':
            draw_str.append(F)
        elif key=='D':
            draw_str.append(D)
        elif  key=='L':
            draw_str.append(L)
        elif  key=='B':
            draw_str.append(B)   
#上面    
    cv2.rectangle(draw, (1600, 1600-1500), (1600+500,1600-1000), draw_str[0],-1)
    cv2.rectangle(draw, (1600+500, 1600-1500), (1600+1000, 1600-1000), draw_str[1], -1)
    cv2.rectangle(draw, (1600+1000, 1600-1500), (1600+1500,1600-1000),draw_str[2], -1)
    cv2.rectangle(draw, (1600, 1600-1000), (1600+500, 1600-500), draw_str[3], -1)
    cv2.rectangle(draw, (1600+500, 1600-1000), (1600+1000, 1600-500),draw_str[4],-1)
    cv2.rectangle(draw, (1600+1000,1600-1000), (1600+1500, 1600-500),draw_str[5], -1)
    cv2.rectangle(draw, (1600,1600-500), (1600+500, 1600),draw_str[6], -1)
    cv2.rectangle(draw, (1600+500, 1600-500), (1600+1000,1600),draw_str[7], -1)
    cv2.rectangle(draw, (1600+1000,1600-500), (1600+1500, 1600),draw_str[8], -1)
    cv2.putText(draw, 'U', (1600+500+125, 1600-1000+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50)
#右面
    cv2.rectangle(draw, (3100, 1600), (3100+500,1600+500),draw_str[9],-1)
    # Color 2
    cv2.rectangle(draw, (3100+500, 1600), (3100+1000, 1600+500), draw_str[10], -1)
    # Color 3
    cv2.rectangle(draw, (3100+1000, 1600), (3100+1500,1600+500),draw_str[11], -1)
    # Color 4
    cv2.rectangle(draw, (3100, 1600+500), (3100+500, 1600+1000),draw_str[12], -1)
    # Color 5
    cv2.rectangle(draw, (3100+500, 1600+500), (3100+1000, 1600+1000),draw_str[13],-1)
    # Color 6
    cv2.rectangle(draw, (3100+1000,1600+500), (3100+1500, 1600+1000),draw_str[14], -1)
    # Color 7
    cv2.rectangle(draw, (3100, 1600+1000), (3100+500, 1600+1500), draw_str[15], -1)
    # Color 8
    cv2.rectangle(draw, (3100+500, 1600+1000), (3100+1000,1600+1500),draw_str[16], -1)
    # Color 9
    cv2.rectangle(draw, (3100+1000,1600+1000), (3100+1500, 1600+1500),draw_str[17], -1)
    cv2.putText(draw, 'R', (3100+500+125, 1600+500+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50) 
#前面
    cv2.rectangle(draw, (1600, 1600), (1600+500,1600+500), draw_str[18],-1)
    # Color 2
    cv2.rectangle(draw, (1600+500, 1600), (1600+1000, 1600+500), draw_str[19], -1)
    # Color 3
    cv2.rectangle(draw, (1600+1000, 1600), (1600+1500,1600+500), draw_str[20], -1)
    # Color 4
    cv2.rectangle(draw, (1600, 1600+500), (1600+500, 1600+1000), draw_str[21], -1)
    # Color 5
    cv2.rectangle(draw, (1600+500, 1600+500), (1600+1000, 1600+1000), draw_str[22],-1)
    # Color 6
    cv2.rectangle(draw, (1600+1000,1600+500), (1600+1500, 1600+1000), draw_str[23], -1) 
    # Color 7
    cv2.rectangle(draw, (1600, 1600+1000), (1600+500, 1600+1500),draw_str[24], -1)
    # Color 8
    cv2.rectangle(draw, (1600+500, 1600+1000), (1600+1000,1600+1500),draw_str[25], -1)
    # Color 9
    cv2.rectangle(draw, (1600+1000,1600+1000), (1600+1500, 1600+1500),draw_str[26], -1)
    cv2.putText(draw, 'F', (1600+500+125, 1600+500+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50)
#下面
    cv2.rectangle(draw, (1600, 1600+1500), (1600+500,1600+2000),draw_str[27],-1)
    # Color 2
    cv2.rectangle(draw, (1600+500, 1600+1500), (1600+1000, 1600+2000), draw_str[28], -1)
    # Color 3
    cv2.rectangle(draw, (1600+1000, 1600+1500), (1600+1500,1600+2000), draw_str[29], -1)
    # Color 4
    cv2.rectangle(draw, (1600, 1600+2000), (1600+500, 1600+2500),draw_str[30], -1)
    # Color 5
    cv2.rectangle(draw, (1600+500, 1600+2000), (1600+1000, 1600+2500), draw_str[31],-1)
    # Color 6
    cv2.rectangle(draw, (1600+1000,1600+2000), (1600+1500, 1600+2500),draw_str[32], -1)
    # Color 7
    cv2.rectangle(draw, (1600, 1600+2500), (1600+500, 1600+3000), draw_str[33], -1)
    # Color 8
    cv2.rectangle(draw, (1600+500, 1600+2500), (1600+1000, 1600+3000),draw_str[34], -1)
    # Color 9
    cv2.rectangle(draw, (1600+1000,1600+2500), (1600+1500,  1600+3000), draw_str[35], -1)
    cv2.putText(draw, 'D', (1600+500+125, 1600+2000+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50)  
#左面
    cv2.rectangle(draw, (1600-1500, 1600), (1600-1000,1600+500), draw_str[36],-1)
    # Color 2
    cv2.rectangle(draw, (1600-1000, 1600), (1600-500, 1600+500), draw_str[37], -1)
    # Color 3
    cv2.rectangle(draw, (1600-500, 1600), (1600,1600+500), draw_str[38], -1)
    # Color 4
    cv2.rectangle(draw, (1600-1500, 1600+500), (1600-1000, 1600+1000), draw_str[39], -1)
    # Color 5
    cv2.rectangle(draw, (1600-1000, 1600+500), (1600-500, 1600+1000), draw_str[40],-1)
    # Color 6
    cv2.rectangle(draw, (1600-500,1600+500), (1600, 1600+1000), draw_str[41], -1)
    # Color 7
    cv2.rectangle(draw, (1600-1500, 1600+1000), (1600-1000, 1600+1500), draw_str[42], -1)
    # Color 8
    cv2.rectangle(draw, (1600-1000, 1600+1000), (1600-500,1600+1500), draw_str[43], -1)
    # Color 9
    cv2.rectangle(draw, (1600-500,1600+1000), (1600, 1600+1500), draw_str[44], -1)
    cv2.putText(draw, 'L', (1600-1000+125, 1600+500+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50)    
#后面
    cv2.rectangle(draw, (4600, 1600), (4600+500,1600+500),  draw_str[45],-1)
    # Color 2
    cv2.rectangle(draw, (4600+500, 1600), (4600+1000, 1600+500), draw_str[46], -1)
    # Color 3
    cv2.rectangle(draw, (4600+1000, 1600), (4600+1500,1600+500),  draw_str[47], -1)
    # Color 4
    cv2.rectangle(draw, (4600, 1600+500), (4600+500, 1600+1000), draw_str[48], -1)
    # Color 5
    cv2.rectangle(draw, (4600+500, 1600+500), (4600+1000, 1600+1000),  draw_str[49],-1)
    # Color 6
    cv2.rectangle(draw, (4600+1000,1600+500), (4600+1500, 1600+1000),  draw_str[50], -1)
    # Color 7
    cv2.rectangle(draw, (4600, 1600+1000), (4600+500, 1600+1500),  draw_str[51], -1)
    # Color 8
    cv2.rectangle(draw, (4600+500, 1600+1000), (4600+1000,1600+1500),  draw_str[52], -1)
    # Color 9
    cv2.rectangle(draw, (4600+1000,1600+1000), (4600+1500, 1600+1500), draw_str[53], -1)
    cv2.putText(draw, 'B', (4600+500+125, 1600+500+400), cv2.FONT_HERSHEY_COMPLEX, 15, (0, 0, 0), 50)    
    sum1=0
    sum2=0
    for i in range(13):
        cv2.line(draw, (1600-1500+sum1,1600-1500), (1600-1500+sum1,1600+3000),(0,0,0),50)   
        sum1=sum1+500  
    for i in range(10):
        cv2.line(draw, (1600-1500,1600-1500+sum2), (1600+4500,1600-1500+sum2),(0,0,0),50)   
        sum2=sum2+500     
    cv2.rectangle(draw, (0, 0), (1575, 1575),  (255, 255, 255), -1)
    cv2.rectangle(draw, (3125, 0), (6250, 1575),  (255, 255, 255), -1)
    cv2.rectangle(draw, (0, 3125), (1575, 4700),  (255, 255, 255), -1)
    cv2.rectangle(draw, (3125, 3125), (6250, 4700),  (255, 255, 255), -1)
    
    
    cv2.imwrite("02.png", draw)
    img_pil = Image.open("/home/mzh/02.png")
    print(img_pil.size) 
    img_pil = img_pil.resize((640, 480))
    print(img_pil.size) 
    img_pil.save("new.png")
    img = cv2.imread("new.png")
    img_encode = cv2.imencode('.jpg', img)[1]
    print(len(img_encode))
    print(len(img_encode))
    data_encode = np.array(img_encode)
    data = data_encode.tobytes()
    a=0
    # 发送数据:
    #UDP
    UDP_socket = socket(AF_INET, SOCK_DGRAM)
    while a<10:
        UDP_socket.sendto(data, ('192.168.3.8', 3000))
        a+=1
        #print(a)
        time.sleep(0.003)
    # 关闭
    UDP_socket.close()
#拍摄魔方照片并进行颜色识别
def colorMatch():

    cap1 = cv2.VideoCapture(0)
    cap2 = cv2.VideoCapture(2)
    cap3 = cv2.VideoCapture(3)


    if not cap1.isOpened():
        print("无法打开摄像头")
        exit()
    if not cap3.isOpened():
        print("无法打开摄像头")
        exit()
    if not cap2.isOpened():
        print("无法打开摄像头")
        exit()

    ret0, frame0 = cap1.read()
    ret2, frame2 = cap2.read()
    ret3, frame3 = cap3.read()

    if not ret0:
        print("无法读取帧")
        cap1.release()
        exit()
    if not ret2:
        print("无法读取帧")
        cap2.release()
        exit()
    if not ret2:
        print("无法读取帧")
        cap2.release()
        exit()

    image0_path = "p0.jpg"
    image1_path = "p1.jpg"
    image2_path = "p2.jpg"
    image3_path = "p3.jpg"

    cv2.imwrite(image1_path, frame0)
    cv2.imwrite(image2_path, frame2)
    cv2.imwrite(image3_path, frame3)

    img = cv2.imread("p1.jpg")
    img1 = cv2.imread("p3.jpg")
    img2 = cv2.imread("p2.jpg")

        #颜色阈值
    white_max =(179, 47, 255)         #D
    white_min =(0, 0, 115)
    red_max =(2, 255, 255)        #F
    red_min =(0, 75,0)
    yellow_max =(37, 255, 255)       #U
    yellow_min =(20, 37, 0)
    orange_max =(10, 255, 255)       #B
    orange_min =(0, 51, 176)
    blue_max =(149, 255, 255)         #L
    blue_min =(97, 100, 0)
    green_max =(86, 255, 255)         #R
    green_min =(45, 86, 0)

    #color_list = []
    color_list =[1,2,3,4,'U',6,7,8,9,
                10,11,12,13,'R',15,16,17,18,
                19,20,21,22,'F',24,25,26,27,
                28,29,30,31,'D',33,34,35,36,
                37,38,39,40,'L',42,43,44,45,
                46,47,48,49,'B',51,52,53,54]


    #透视变换
    width = 300
    height = 300

#图片1
    pts1 = np.float32([[786,202],[826,397],[614,297],[609,61]])     #上
    pts2_1 = np.float32([[609,306],[808,415],[630,484],[429,426]])      #右
    pts3 = np.float32([[603,67],[597,294],[421,413],[450,210]])    #前
    shift1 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    shift2 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    shift3_1 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    matrix1 = cv2.getPerspectiveTransform(pts1,shift1)         #获得变换矩阵
    matrix2 = cv2.getPerspectiveTransform(pts2_1,shift2)
    matrix3 = cv2.getPerspectiveTransform(pts3,shift3_1)
    imgoutput1 = cv2.warpPerspective(img,matrix1,(width,height))            #扭曲
    imgoutput2_1 = cv2.warpPerspective(img,matrix2,(width,height))
    imgoutput3 = cv2.warpPerspective(img,matrix3,(width,height))
    #cv2.imshow("imgoutput1shang",imgoutput1)
    #cv2.imshow("imgoutput2_1you",imgoutput2_1)
    #cv2.imshow("imgoutput3qian",imgoutput3)
    filename = 'imgoutput3qian.jpg'
    #cv2.imwrite(filename, imgoutput3)

    #图片2
    pts4 = np.float32([[534,340],[470,147],[670,252],[693,453]])     #下
    pts2_2 = np.float32([[664,30],[880,98],[667,247],[479,139]])      #右
    pts5 = np.float32([[880,103],[841,315],[699,447],[689,248]])    #后
    shift4 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    shift5 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    shift3_2 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    matrix4 = cv2.getPerspectiveTransform(pts4,shift4)         #获得变换矩阵
    matrix2_2 = cv2.getPerspectiveTransform(pts2_2,shift5)
    matrix5 = cv2.getPerspectiveTransform(pts5,shift3_2)
    imgoutput4 = cv2.warpPerspective(img1,matrix4,(width,height))            #扭曲
    imgoutput2_2 = cv2.warpPerspective(img1,matrix2_2,(width,height))
    imgoutput5 = cv2.warpPerspective(img1,matrix5,(width,height))
    #cv2.imshow("imgoutput4xia",imgoutput4)
    #cv2.imshow("imgoutput5hou",imgoutput5)
    #cv2.imshow("imgoutput2_2you",imgoutput2_2)
    filename = 'imgoutput4xia.jpg'
    #cv2.imwrite(filename, imgoutput4)
    filename = 'imgoutput5hou.jpg'
    #cv2.imwrite(filename, imgoutput5)


    #图片3
    pts6 = np.float32([[880,547],[458,551],[351,145],[993,136]])     #左
    #pts7 = np.float32([[565,65],[483,337],[216,330],[155,67]])     #左
    shift6 = np.float32([[0,0],[width,0],[width,height],[0,height]])
    matrix6 = cv2.getPerspectiveTransform(pts6,shift6)         #获得变换矩阵
    imgoutput6 = cv2.warpPerspective(img2,matrix6,(width,height))            #扭曲
    #cv2.imshow("imgoutput6zuo",imgoutput6)
    filename = 'imgoutput6zuo.jpg'
    #cv2.imwrite(filename, imgoutput6)


    #imgoutput1上
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput1[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j)] = 'U'
                else:
                    if orange_bili >= 0.2:
                        color_list[(3*i+j)] = 'B'
            if blue_bili >= 0.2:
                color_list[(3 * i + j)] = 'L'
            if white_bili >= 0.6:
                color_list[(3 * i + j)] = 'D'
            if green_bili >= 0.2:
                color_list[(3 * i + j)] = 'R'

    #imgoutput2_1
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput2_1[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j+9)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j+9)] = 'U'
                else:
                    if orange_bili >= 0.2:
                        color_list[(3*i+j+9)] = 'B'
            if blue_bili >= 0.2:
                color_list[(3 * i + j+9)] = 'L'
            if white_bili >= 0.6:
                color_list[(3 * i + j+9)] = 'D'
            if green_bili >= 0.2:
                color_list[(3 * i + j+9)] = 'R'
    #imgoutput3前
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput3[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j+18)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j+18)] = 'U'
                else:
                    if orange_bili >= 0.2:
                        color_list[(3*i+j+18)] = 'B'
            if blue_bili >= 0.2:
                color_list[(3 * i + j + 18)] = 'L'
            if white_bili >= 0.6:
                color_list[(3 * i + j + 18)] = 'D'
            if green_bili >= 0.2:
                color_list[(3 * i + j + 18)] = 'R'
    #imgoutput4下
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput4[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j+27)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j+27)] = 'U'
                else:
                    if orange_bili >= 0.2:
                        color_list[(3*i+j+27)] = 'B'
            if blue_bili >= 0.2:
                color_list[(3 * i + j + 27)] = 'L'
            if white_bili >= 0.6:
                color_list[(3 * i + j + 27)] = 'D'
            if green_bili >= 0.2:
                color_list[(3 * i + j + 27)] = 'R'
    #imgoutpu6左
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput6[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j+36)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j+36)] = 'U'
                else:
                    if blue_bili >= 0.2:
                        color_list[(3*i+j+36)] = 'L'
                    if white_bili >= 0.6:
                        color_list[(3*i+j+36)] = 'D'
                    if orange_bili >= 0.2:
                        color_list[(3*i+j+36)] = 'B'
                    if green_bili >= 0.2:
                        color_list[(3*i+j+36)] = 'R'

    #imgoutput5后
    for i in range(3):
        for j in range(3):
            y_start = i*width//3
            y_end = (i+1)*width//3
            x_start = j * width // 3
            x_end = (j + 1) * width // 3
            pic = imgoutput5[y_start:y_end,x_start:x_end]
            # 生成唯一的文件名并保存图片块
            #filename = f'image_blocks_{i}_{j}.jpg'
            #cv2.imwrite(filename, pic1)
            hsv = cv2.cvtColor(pic,cv2.COLOR_BGR2HSV)
            mask_red = cv2.inRange(hsv,red_min,red_max)
            red_bili = cv2.countNonZero(mask_red)/(pic.size/3)
            mask_yellow = cv2.inRange(hsv, yellow_min, yellow_max)
            yellow_bili = cv2.countNonZero(mask_yellow) / (pic.size / 3)
            mask_blue = cv2.inRange(hsv, blue_min, blue_max)
            blue_bili = cv2.countNonZero(mask_blue) / (pic.size / 3)
            mask_white = cv2.inRange(hsv, white_min, white_max)
            white_bili = cv2.countNonZero(mask_white) / (pic.size / 3)
            mask_orange = cv2.inRange(hsv, orange_min, orange_max)
            orange_bili = cv2.countNonZero(mask_orange) / (pic.size / 3)
            mask_green = cv2.inRange(hsv, green_min, green_max)
            green_bili = cv2.countNonZero(mask_green) / (pic.size / 3)
            if red_bili >= 0.1:
                color_list[(3*i+j+45)] = 'F'
            else:
                if yellow_bili >= 0.2:
                    color_list[(3*i+j+45)] = 'U'
                else:
                    if blue_bili >= 0.2:
                        color_list[(3*i+j+45)] = 'L'
                    if white_bili >= 0.6:
                        color_list[(3*i+j+45)] = 'D'
                    if orange_bili >= 0.2:
                        color_list[(3*i+j+45)] = 'B'
                    if green_bili >= 0.2:
                        color_list[(3*i+j+45)] = 'R'

    color_list[4] = 'U'
    color_list[4+9] = 'R'
    color_list[4+9+9] = 'F'
    color_list[4+9+9+9] = 'D'
    color_list[4+9+9+9+9] = 'L'
    color_list[4+9+9+9+9+9] = 'B'

    print(color_list)
    cap1.release()
    cap2.release()
    cap3.release()
    cv2.destroyAllWindows()
    return color_list
#替换Kociembia给出的复原步骤中不合法的符号
def String_change(x):
    # if x == "F":
    #     return 0x11
    # elif x == "F'":
    #     return 0x12
    # elif x == "F2":
    #     return 0x13
    # elif x == "B":
    #     return 0x21
    # elif x == "B'":
    #     return 0x22
    # elif x == "B2":
    #     return 0x23
    # elif x == "L":
    #     return 0x31
    # elif x == "L'":
    #     return 0x32
    # elif x == "L2":
    #     return 0x33
    # elif x == "R":
    #     return 0x41
    # elif x == "R'":
    #     return 0x42
    # elif x == "R2":
    #     return 0x43
    # elif x == "U":
    #     return 0x51
    # elif x == "U'":
    #     return 0x52
    # elif x == "U2":
    #     return 0x53
    # elif x == "D":
    #     return 0x61
    # elif x == "D'":
    #     return 0x62
    # elif x == "D2":
    #     return 0x63
    if x == "F'":
        return "F3"
    elif x == "F":
        return "F"
    elif x == "F2":
        return "F2"
    elif x == "B'":
        return "B3"
    elif x == "B":
        return "B"
    elif x == "B2":
        return "B2"
    elif x == "L'":
        return "L3"
    elif x == "L":
        return "L"
    elif x == "L2":
        return "L2"
    elif x == "R'":
        return "R3"
    elif x == "R":
        return "R"
    elif x == "R2":
        return "R2"
    elif x == "U'":
        return "U3"
    elif x == "U":
        return "U"
    elif x == "U2":
        return "U2"
    elif x == "D'":
        return "D3"
    elif x == "D":
        return "D"
    elif x == "D2":
        return "D2"
#ros回调函数，向串口发送复原步骤   
def doserial(msg):
    print("接收上位机串口指令正常")
    ser=serial.Serial("/dev/ttyACM0",115200,timeout=0.5)
    ser.write(result.encode('utf-8'))
    ser.close()
    print("串口发送正常")
#ros回调函数，执行颜色识别函数colorMatch、计算复原步骤并将其发送给手机app
def docolor(msg):
    print("开始识别")   
    time_start=time.time() 

    # get_str=colorMatch()  
    # if isinstance(get_str, list):
    #     get_str = ''.join(get_str)  # 将列表元素连接成一个字符串 
    # print('当前颜色:',get_str)

    #调试用，手动更改识别后的魔方颜色
    get_str="DRLUUBFBRBLURRLRUBLRDDFDLFUFUFFDBRDUBRUFLLFDDBFLUBLRBD"
    solve_str=kociemba.solve(get_str)
    output=solve_str.split()
    #print(solve_str)
    #print(output)
    drawcolor(get_str)     
    time_end=time.time()
    print ('所需时间:',time_end-time_start,'s')
    i = 0
    for x in output:
        b =  String_change(x)
        output[i] = b
        i += 1
    #print(output)
    new_socket.send(" ".join(output).encode('utf-8')) 
    global result      
    result = " ".join(output) + "a"
    #调试用，手动更改result的值
    #result = "R2 U B2 R D2 B L F D R3 F3 U2 D2 L U2 R2 D2 B2 R L2a"
    print("执行指令：",result)
    
if __name__ == '__main__':
        rospy.init_node("deal_color")

        # 1、创建server-socket      TCP协议
        server_socket = socket(AF_INET, SOCK_STREAM)
        server_socket.setsockopt(SOL_SOCKET, SO_REUSEADDR, 1)      
        # 2、创建目标服务器，绑定一个IP和端口  服务器里面空的字符串代表server_socket绑定这台机器下的任何ip地址
        host_port = ('', 2000)
        server_socket.bind(host_port)
        # 3、监听服务器的socket,listen让socket处于被动。这时就可以接收客户端的连接请求了
        server_socket.listen(5)  # 一般为5，表示客户端线程挂起的个数
        print("正在等待客户端连接")
        # 4、等待客户端的连接请求,当前函数是线程阻塞的函数，accept返回2个值，第一个：新的socket，第二个：客户端地址
        # 新创建的socket是server_socket中的子socket，只是和当前的客户端（一个客户端）收发数据
        new_socket, client_addr = server_socket.accept() 
        print("连接成功")

        #ros回调函数，每当有一个新的消息发布到该话题时，就会触发执行一次回调函数，起到一个点动的开关的作用
        #手机app通过WebSocket通信和rosbridge连接，当手机app向其发送一个json格式的数据时，rosbridge会将其转化成话题消息发布出去，实现非ros系统和ros系统的话题通信
        #手机app发布开启颜色识别的话题switch_color后，调用回调函数docolor
        sub = rospy.Subscriber("switch_color",cube_solver_msgs,docolor,queue_size=10)
        #手机app发布向串口发送信息的话题switch_serial后，调用回调函数doserial
        sub = rospy.Subscriber("switch_serial",cube_solver_msgs,doserial,queue_size=10)
        
        rospy.spin()

	

