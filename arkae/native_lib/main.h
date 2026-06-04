#ifndef __MAIN_H__
#define __MAIN_H__

#include <windows.h>
using namespace std;

/*  To use this exported function of dll, include this header
 *  in your project.
 */

#ifdef BUILD_DLL
    #define DLL_EXPORT __declspec(dllexport)
#else
    #define DLL_EXPORT __declspec(dllimport)
#endif


#ifdef __cplusplus
extern "C"
{
#endif

var DLL_EXPORT Main();

#ifdef __cplusplus
}
#endif

#endif // __MAIN_H__
