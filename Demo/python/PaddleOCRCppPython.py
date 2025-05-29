import os
import ctypes
from ctypes import *
import json
from datetime import datetime
paddleOCR=cdll.LoadLibrary(".\PaddleOCR.dll")
encode="gbk" 
root="./"
cls_infer =root+"/inference/ch_ppocr_mobile_v2.0_cls_infer"
rec_infer = root+"/inference/PP-OCRv5_mobile_rec_infer"
det_infer = root+"/inference/PP-OCRv5_mobile_det_infer"
ocrkeys = root+"/inference/ppocr_keys.txt"
configfile = root+"/inference/PaddleOCR.config.json"
p_cls_infer=cls_infer.encode(encode)
p_rec_infer=rec_infer.encode(encode)
p_det_infer=det_infer.encode(encode)
p_ocrkeys=ocrkeys.encode(encode)

def main():
    with open(configfile, 'r', encoding='utf-8') as file:
   		 parameterjson = file.read()
    paddleOCR.EnableJsonResult(False)
    paddleOCR.Initializejson( p_det_infer,  p_cls_infer,  p_rec_infer,  p_ocrkeys, parameterjson.encode(encode))
    result=""
    paddleOCR.Detect.restype = ctypes.c_wchar_p
    imagepath=os.path.abspath('.')+"\\image\\"
    imagefiles=os.listdir(imagepath)
    for image in imagefiles:
       imagefile=imagepath+image
       t1= datetime.now()
       result= paddleOCR.Detect(imagefile.encode(encode))
       t2=datetime.now()
       c=t2-t1
       print("time:",c.total_seconds()*1000)
       print(result)
if __name__=="__main__":
    main()
    input() 
   
