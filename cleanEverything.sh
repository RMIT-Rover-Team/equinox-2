#!/bin/bash

cd hardwareFakes
defcombuild cleanall
cd ..

cd basestation

cd backend
rm -rvf DEFCOM/*
cp -rv /opt/DEFCOM/PythonLib/DEFCOM/* DEFCOM/
cd ..

cd defnodes
defcombuild cleanall
cd ..

cd independent-controls
defcombuild cleanall
cd ..

cd ..

cd minirover-onboard/defnodes
defcombuild cleanall
cd ../..

cd onboard/defnodes
defcombuild cleanall
cd ../..