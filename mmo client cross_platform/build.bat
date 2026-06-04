"C:\Program Files\CodeBlocks\codeblocks.exe" "app\src\main\cpp\main.cbp" --build

copy "app\src\main\cpp\Lost Dungeons.exe" "build\PC-Lost_Dungeons\" /Y
copy "app\src\main\cpp\PlayerIOMid.dll" "build\PC-Lost_Dungeons\" /Y
rmdir /s "build\PC-Lost_Dungeons\res" /Q
xcopy app\src\main\cpp\res "build\PC-Lost_Dungeons\res" /E /I

cd build
del PC-Lost_Dungeons.rar
"C:\Program Files\WinRAR\Rar.exe" a -r PC-Lost_Dungeons.rar PC-Lost_Dungeons
cd ../


cd build/
del Android-Lost_Dungeons.apk
cd ../

cd app\build\outputs\apk\release\
del app-release-unsigned-a.apk
cd ../../../../../

rmdir /s app\src\main\assets\res /Q
xcopy app\src\main\cpp\res app\src\main\assets\res /E /I
CALL gradlew assembleRelease

CALL sdk\zipalign -v 4 app\build\outputs\apk\release\app-release-unsigned.apk app\build\outputs\apk\release\app-release-unsigned-a.apk
CALL sdk\apksigner sign --ks "keystore.jks" --ks-pass pass:"john123" --out build/Android-Lost_Dungeons.apk app/build/outputs/apk/release/app-release-unsigned-a.apk

rmdir /s app\src\main\assets\res /Q

cd app\build\outputs\apk\release\
del app-release-unsigned-a.apk
cd ../../../../../


CALL CALL sdk\apksigner verify build/Android-Lost_Dungeons.apk
cd build
del Android-Lost_Dungeons.apk.idsig

