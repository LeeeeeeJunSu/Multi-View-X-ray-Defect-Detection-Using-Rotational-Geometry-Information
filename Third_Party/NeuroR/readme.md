#python nrt library

        The supported Python versions are 3.10 to 3.13.
        There are whl files for each Python version in the ./python path.

        python 3.10 : nrt-5.0.3-cp310-cp310-win_amd64.whl
        python 3.11 : nrt-5.0.3-cp311-cp311-win_amd64.whl
        python 3.12 : nrt-5.0.3-cp312-cp312-win_amd64.whl
        python 3.13 : nrt-5.0.3-cp313-cp313-win_amd64.whl

        You can install the nrt python package with the command below.

        pip install nrt-5.0.3-cp00-cp00-win_amd64.whl
        
        In order to run nrt's python sample code, you need to have Numpy and opencv packages installed.
       
        Go to the ./NRT_example/NRT_PYTHON_Example path and run the following command

        pip install -r requirements_{your python version}.txt


# Sample code 

Sample code for each programming language is included in the path below.
     
        NRT_example\NRT_CPP_Example
        NRT_example\NRT_CSharp_Example
        NRT_example\NRT_PYTHON_Example
  
# dongle_chk (c++, c#)

    If you want to check your device's dongle connection,
    please use the following code 'bool dongle_chk.isDongleExist()'.
    With this API you may check the dongle connection, but not the license information.
    
        include/dongle_chk.h
        lib/debug/dongle_chk_debug.lib
        lib/debug/dongle_chk_debug.dll
        lib/release/dongle_chk.lib
        lib/release/dongle_chk.dll


