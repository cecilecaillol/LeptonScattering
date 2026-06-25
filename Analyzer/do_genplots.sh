scram b -j 8
GenPlots /afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Ntuplizer/test/mmmm_el_gen.root output/output_gen/mmmm_el_gen.root
GenPlots /afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Ntuplizer/test/mmmm_sda_gen.root output/output_gen/mmmm_sda_gen.root
GenPlots /afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Ntuplizer/test/epmp_el_gen.root output/output_gen/epmp_el_gen.root
GenPlots /afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Ntuplizer/test/epmp_sda_gen.root output/output_gen/epmp_sda_gen.root
python3 DrawGen.py
