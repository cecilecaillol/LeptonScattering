FiducialLeptonScattering_mumu_run3
echo "* autoMCStats 0.0" | tee -a  fidmumu_all_1_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidmumu_all_2_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidmumu_all_3_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidmumu_all_8_13p6TeV_.txt
echo "* autoMCStats 0.0" | tee -a  fidmumu_all_9_13p6TeV_.txt
combineCards.py fidmumu_all_1_13p6TeV_.txt fidmumu_all_2_13p6TeV_.txt fidmumu_all_3_13p6TeV_.txt fidmumu_all_4_13p6TeV_.txt fidmumu_all_5_13p6TeV_.txt fidmumu_all_6_13p6TeV_.txt fidmumu_all_7_13p6TeV_.txt fidmumu_all_8_13p6TeV_.txt fidmumu_all_9_13p6TeV_.txt > fid_mumu_run3.txt
text2workspace.py fid_mumu_run3.txt
combine -M FitDiagnostics fid_mumu_run3.root --expectSignal=1 --robustFit=1 --cminDefaultMinimizerStrategy 0 --rMin -5 -t -1

