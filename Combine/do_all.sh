sh do_run2.sh
sh do_run3.sh

combineCards.py run2=mmscat_run2.txt run3=mmscat_run3.txt > mmscat_cmb.txt
combineCards.py run2=final_run2.txt run3=final_run3.txt > final_cmb.txt
text2workspace.py final_cmb.txt
combine -M FitDiagnostics final_cmb.root --expectSignal=1 --robustFit=1 --cminDefaultMinimizerStrategy 0 --rMin -5 -t -1
cp fitDiagnosticsTest.root fitDiagnosticsTest_cmb.root
PostFitShapesFromWorkspace --output postfit.root -f fitDiagnosticsTest_cmb.root:fit_b --postfit=true --sampling -d final_cmb.txt -w final_cmb.root
python3 Extend_postfit.py
python3 Draw_postfit.py
python3 Draw_bkgsub.py
