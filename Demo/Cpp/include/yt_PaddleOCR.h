#pragma once
// Copyright (c) 2021 饶玉田 Authors. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <include/yt_Parameter.h>
#include <vector>
#include <codecvt>

#ifdef _WIN32
#define DllExport   __declspec( dllexport )
#else
#define DllExport    
#endif 
using namespace std;

//导出C函数
extern "C" {

	/// <summary>
	/// add the license file
	/// </summary>
	/// <param name="licfile">the file of license</param>
	DllExport void libaddLicense(char* licfile);
	/// <summary>
	/// Initialize the OCREngine by model path and OCRParameter object
	/// </summary>
	/// <param name="det_infer">det  model path</param>
	/// <param name="cls_infer">cls  model path</param>
	/// <param name="rec_infer">rec  model path</param>
	/// <param name="keys">rec  model dict</param>
	/// <param name="parameter">OCRParameter object</param>
	/// <returns>the pointer of OCREngine ，0 is  failure. can  get the error info by  GetError()  </returns>
	DllExport uintptr_t Initialize(char* det_infer, char* cls_infer, char* rec_infer, char* keys, OCRParameter parameter);
	/// <summary>
	/// Initialize the OCREngine by model path and OCRParameter object
	/// </summary>
	/// <param name="det_infer">det  model path</param>
	/// <param name="cls_infer">cls  model path</param>
	/// <param name="rec_infer">rec  model path</param>
	/// <param name="keys">rec  model dict</param>
	/// <param name="parameterjson">OCRParameter parameterjson string</param>
	/// <returns>the pointer of OCREngine ，0 is  failure. can  get the error info by  GetError()  </returns>
	DllExport uintptr_t Initializejson(char* modelPath_det_infer, char* modelPath_cls_infer, char* modelPath_rec_infer, char* keys, char* parameterjson);
	/// <summary>
	/// Whether to use ANSI result format.for python,go,linux.defaut is false
	/// </summary>
	/// <param name="enable">true is ANSI result format.defaut is false</param>
	/// <returns>None</returns>
	DllExport void EnableANSIResult(bool enable);
	/// <summary>
	///  Whether to use Json result string.defaut is true
	/// </summary>
	/// <param name="engine_p">the pointer of OCREngine. can get by  Initialize(...) or Initializejson(...)  </param>
	/// <param name="enable">true is Json result string.defaut is true</param>
	/// <returns>None</returns>
	DllExport void EnableJsonResult(uintptr_t engine_p, bool enable);
	DllExport void libEnableDetUseRect(uintptr_t engine_p, bool enable);

	DllExport bool libModifyParameter(uintptr_t engine_p, ModifyParameter parameter);
	//DllExport char* DetectMat(uintptr_t engine,cv::Mat& cvmat);
	DllExport char* Detect(uintptr_t engine, char* imagefile);
	DllExport char* DetectByte(uintptr_t engine, char* imagebytedata, size_t* size);
	DllExport char* DetectBase64(uintptr_t engine, char* imagebase64);
	DllExport char* DetectByteData(uintptr_t engine, char* img, int nWidth, int nHeight, int nChannel);
	DllExport void FreeEngine(uintptr_t engine);

	DllExport bool StructureInitialize(char* modelPath_det_infer, char* modelPath_rec_infer, char* keys, char* table_model_dir, char* table_char_dict_path, StructureParameter parameter);
	DllExport bool StructureInitializejson(char* modelPath_det_infer, char* modelPath_rec_infer, char* keys, char* table_model_dir, char* table_char_dict_path, char* parameterjson);
	//DllExport char* GetStructureDetectMat(uintptr_t engine,cv::Mat& cvmat);
	DllExport char* GetStructureDetectFile(char* imagefile);
	DllExport char* GetStructureDetectByte(char* imagebytedata, size_t* size);
	DllExport char* GetStructureDetectBase64(char* imagebase64);
	DllExport void FreeStructureEngine();
	DllExport char* GetError();

};
