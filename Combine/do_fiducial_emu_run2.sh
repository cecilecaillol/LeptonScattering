FiducialLeptonScattering_emu_run2
echo "* autoMCStats 0.0" | tee -a  fidemu_all_5_13TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_6_13TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_7_13TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidemu_all_8_13TeV_.txt
combineCards.py fidemu_all_1_13TeV_.txt fidemu_all_2_13TeV_.txt fidemu_all_3_13TeV_.txt fidemu_all_4_13TeV_.txt fidemu_all_5_13TeV_.txt fidemu_all_6_13TeV_.txt fidemu_all_7_13TeV_.txt fidemu_all_8_13TeV_.txt > fid_emu_run2.txt
text2workspace.py fid_emu_run2.txt
combine -M FitDiagnostics fid_emu_run2.root --expectSignal=1 --robustFit=1 --cminDefaultMinimizerStrategy 0 --rMin -5 -t -1

