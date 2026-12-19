#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Claude Code
 @Date: 2026/12/03 18:30:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _FASTDFS_COMPAT_H_
#define _FASTDFS_COMPAT_H_

/*
 * FastDFS common_define.h redeclares pthread_mutexattr_settype without the
 * exception specification used by <pthread.h>, which is rejected by the
 * Visual Studio Linux IntelliSense parser (E0541). Rename only the redeclared
 * symbol while including the third-party header; the FastDFS library itself
 * is compiled separately and the symbol is not called from this project.
 */
#ifdef LINUX
#include <pthread.h>
#define pthread_mutexattr_settype fastdfs_pthread_mutexattr_settype
#include "FastDfsClient.h"
#undef pthread_mutexattr_settype
#else
#include "FastDfsClient.h"
#endif

#endif // !_FASTDFS_COMPAT_H_
