FiducialXS 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2024/mpmp_el.root output/output_fiducial_2024/mpmp_el.root mpmp_el mpmp
FiducialXS 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2024/mpmp_sda.root output/output_fiducial_2024/mpmp_sda.root mpmp_sda mpmp
FiducialXS 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2024/epmp_el.root output/output_fiducial_2024/epmp_el.root epmp_el epmp
FiducialXS 2024 /eos/cms/store/cmst3/group/slowmuons/LeptonScattering/FID2024/epmp_sda.root output/output_fiducial_2024/epmp_sda.root epmp_sda epmp
hadd -f output/output_fiducial_2024/mpmp.root output/output_fiducial_2024/mpmp_el.root output/output_fiducial_2024/mpmp_sda.root 
hadd -f output/output_fiducial_2024/epmp.root output/output_fiducial_2024/epmp_el.root output/output_fiducial_2024/epmp_sda.root
