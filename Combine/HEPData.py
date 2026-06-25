#!/usr/bin/env python3

import os
import math

import uproot
import numpy as np
from scipy.stats import chi2

from hepdata_lib import Submission, Table, Variable, Uncertainty


##############################################################################
# Configuration
##############################################################################

ROOT_FILE = "input.root"

# Metadata for each directory (= one HEPData table)
#
# Keys must match the directory names inside the ROOT file.
#
TABLE_INFO = {
    "run23_inclusive_prefit": {
        "title": "Figure 1",
        "caption": "Distribution of ...",
        "location": "Figure 1",
        "image": "run23_inclusive_prefit.pdf",
        "thumbnail": "run23_inclusive_prefit.png",
    },
    "run2_emuSS_nt0_prefit": {
        "title": "Figure 2",
        "caption": "Distribution of ...",
        "location": "Figure 2",
        "image": "run2_emuSS_nt0_prefit.pdf",
        "thumbnail": "run2_emuSS_nt0_prefit.png",
    },
}

##############################################################################
# Histogram selection and display names
##############################################################################

HISTOGRAMS = {
    "data_obs": "Data",
    "TotalProcs": "Total prediction",
    "ZZ": r"$ZZ\rightarrow 4\ell$",
    "TotalSig": "Signal",
}

OUTPUT_DIR = "hepdata_submission"

##############################################################################
# Utilities
##############################################################################


def poisson_interval(n, alpha=0.317310507863):

    if n == 0:
        low = 0.0
    else:
        low = float(0.5 * chi2.ppf(alpha / 2., 2 * n))

    high = float(0.5 * chi2.ppf(1. - alpha / 2., 2 * (n + 1)))

    return float(n - low), float(high - n)

def histogram_arrays(hist):

    values = hist.values().astype(float).tolist()
    edges = hist.axis().edges().astype(float).tolist()

    variances = hist.variances()
    if variances is None:
        errors = [0.0] * len(values)
    else:
        errors = np.sqrt(variances).astype(float).tolist()

    return edges, values, errors

##############################################################################
# Create submission
##############################################################################

submission = Submission()

root = uproot.open(ROOT_FILE)

for dirname, directory in root.items():

    # uproot names include cycle numbers
    dirname = dirname.split(";")[0]

    if not isinstance(directory, uproot.reading.ReadOnlyDirectory):
        continue

    info = TABLE_INFO.get(dirname, {})

    table = Table(
       info.get("title", dirname)   # Fall back to the directory name
    )
    #table = Table(dirname)

    ##########################################################################
    # Metadata
    ##########################################################################

    info = TABLE_INFO.get(dirname, {})

    table.description = info.get(
        "caption",
        dirname,
    )

    table.location = info.get(
        "location",
        dirname,
    )

    table.caption = info.get(
        "caption",
        dirname,
    )

    if "image" in info:
        table.add_image(info["image"])

    if "thumbnail" in info:
        table.add_additional_resource(
            description="Thumbnail",
            location=info["thumbnail"],
        )

    ##########################################################################
    # Determine common binning
    ##########################################################################

    histnames = []

    first_hist = None

    for key in directory.keys():
        name = key.split(";")[0]
        obj = directory[key]

        if hasattr(obj, "values"):
            histnames.append(name)
            if first_hist is None:
                first_hist = obj

    if first_hist is None:
        continue

    edges, _, _ = histogram_arrays(first_hist)

    x = Variable("Bin", is_independent=True, is_binned=True, units="")

    x.values = [
        (edges[i], edges[i + 1])
        for i in range(len(edges) - 1)
    ]

    table.add_variable(x)

    ##########################################################################
    # Add one dependent variable per histogram
    ##########################################################################
    
    for histname in sorted(histnames):
    
        # Skip histograms that are not listed
        if histname not in HISTOGRAMS:
            continue
    
        hist = directory[histname]
    
        _, values, errors = histogram_arrays(hist)
    
        # Use a human-readable name in HEPData
        y = Variable(
            HISTOGRAMS[histname],
            is_independent=False,
            is_binned=False,
        )
    
        y.values = values
    
        if histname == "data_obs":
    
            unc = Uncertainty("Poisson")
            unc.is_symmetric = False
    
            unc.values = []
    
            #for n in values:
            #    down, up = poisson_interval(int(round(n)))
            #    unc.values.append((-down, up))
            for n in values:
                down, up = poisson_interval(int(round(n)))
                unc.values.append((-float(down),float(up),))
    
        else:
    
            unc = Uncertainty("stat")
            unc.values = errors
    
        y.add_uncertainty(unc)
    
        table.add_variable(y)

    submission.add_table(table)

##############################################################################
# Write HEPData submission
##############################################################################

submission.create_files(OUTPUT_DIR)

print(f"Wrote HEPData submission to '{OUTPUT_DIR}'")
