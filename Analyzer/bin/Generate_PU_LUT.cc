#include <correction.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace fs = std::filesystem;

using correction::CorrectionSet;

double evaluatePU(
    const std::unique_ptr<CorrectionSet>& cset,
    const std::string& key,
    double nTrueInt)
{
    auto corr = cset->at(key);

    std::vector<correction::Variable::Type> inputs;
    inputs.emplace_back(nTrueInt);
    inputs.emplace_back(std::string("nominal"));

    return corr->evaluate(inputs);
}

struct YearInfo {
    std::string year;
    std::string json;
    std::string correction;
};

int main()
{
    std::vector<YearInfo> years = {

        {
            "y2018",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2018-UL-NanoAODv9/2021-09-10/puWeights.json.gz",
            "Collisions18_UltraLegacy_goldenJSON"
        },

        {
            "y2017",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2017-UL-NanoAODv9/2021-09-10/puWeights.json.gz",
            "Collisions17_UltraLegacy_goldenJSON"
        },

        {
            "y2016preVFP",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2016preVFP-UL-NanoAODv9/2021-09-10/puWeights.json.gz",
            "Collisions16_UltraLegacy_goldenJSON"
        },

        {
            "y2016postVFP",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run2-2016postVFP-UL-NanoAODv9/2021-09-10/puWeights.json.gz",
            "Collisions16_UltraLegacy_goldenJSON"
        },

        {
            "y2022preEE",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-22CDSep23-Summer22-NanoAODv12/2024-01-31/puWeights.json.gz",
            "Collisions2022_355100_357900_eraBCD_GoldenJson"
        },

        {
            "y2022postEE",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-22EFGSep23-Summer22EE-NanoAODv12/2024-01-31/puWeights.json.gz",
            "Collisions2022_359022_362760_eraEFG_GoldenJson"
        },

        {
            "y2023preBPix",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-23CSep23-Summer23-NanoAODv12/2024-01-31/puWeights.json.gz",
            "Collisions2023_366403_369802_eraBC_GoldenJson"
        },

        {
            "y2023postBPix",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-23DSep23-Summer23BPix-NanoAODv12/2024-01-31/puWeights.json.gz",
            "Collisions2023_369803_370790_eraD_GoldenJson"
        },

        {
            "y2025",
	    "/afs/cern.ch/work/c/ccaillol/LeptonScatteringRun3/CMSSW_15_0_2/src/LeptonScattering/Analyzer/Guillelmo_puweights_2025.json.gz",
	    "Cert_Collisions2025_391658_398903_Golden.json"
	},

	{
            "y2024",
            "/cvmfs/cms-griddata.cern.ch/cat/metadata/LUM/Run3-24CDEReprocessingFGHIPrompt-Summer24-NanoAODv15/2026-04-15/puWeights_CDEFGHI.json.gz",
            "Collisions24_CDEFGHI_goldenJSON"
        }
    };

    constexpr int MAX_PU = 200;

    std::ofstream out("pu_lookup_tables.h");

    out << "#pragma once\n\n";
    out << "#include <array>\n\n";
    out << "namespace PU {\n\n";

    for (const auto& y : years) {

        std::cout << "Processing " << y.year << std::endl;

        auto cset = CorrectionSet::from_file(y.json);

        out << "static constexpr std::array<double,"
            << (MAX_PU + 1)
            << "> "
            << y.year
            << " = {{\n";

        for (int npu = 0; npu <= MAX_PU; ++npu) {

            double w = evaluatePU(cset, y.correction, npu);

            out << "    " << std::scientific
                << w;

            if (npu != MAX_PU)
                out << ",";

            out << "\n";
        }

        out << "}};\n\n";
    }

    out << "} // namespace PU\n";

    std::cout << "Wrote pu_lookup_tables.h\n";
}
