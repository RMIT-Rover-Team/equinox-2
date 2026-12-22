#!/bin/bash

cd hardwareFakes
defcombuild cleanall
defcombuild all
cd ..

cd basestation

cd backend
rm -rvf DEFCOM/*
cp -rv /opt/DEFCOM/PythonLib/DEFCOM/* DEFCOM/
cd ..

cd defnodes
defcombuild cleanall
defcombuild all
cd ..

cd independent-controls
defcombuild cleanall
defcombuild all
cd ..

cd ..

cd minirover-onboard/defnodes
defcombuild cleanall
defcombuild all
cd ../..

cd onboard/defnodes
defcombuild cleanall
defcombuild all
cd ../..