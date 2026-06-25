FiducialXS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2018/mpmp_el.root output/output_fiducial_2018/mpmp_el.root mpmp_el mpmp
FiducialXS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2018/mpmp_sda.root output/output_fiducial_2018/mpmp_sda.root mpmp_sda mpmp
FiducialXS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2018/epmp_el.root output/output_fiducial_2018/epmp_el.root epmp_el epmp
FiducialXS 2018 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2018/epmp_sda.root output/output_fiducial_2018/epmp_sda.root epmp_sda epmp
hadd -f output/output_fiducial_2018/mpmp.root output/output_fiducial_2018/mpmp_el.root output/output_fiducial_2018/mpmp_sda.root 
hadd -f output/output_fiducial_2018/epmp.root output/output_fiducial_2018/epmp_el.root output/output_fiducial_2018/epmp_sda.root
