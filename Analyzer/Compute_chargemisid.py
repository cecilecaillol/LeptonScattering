import numpy as np
import ROOT
import argparse

def add_lumi(year):
    lowX=0.55
    lowY=0.835
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.30, lowY+0.16, "NDC")
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.SetTextSize(0.055)
    lumi.SetTextFont (   42 )
    if (year=="2018"): lumi.AddText("2018, 60 fb^{-1} (13 TeV)")
    if (year=="2017"): lumi.AddText("2017, 41 fb^{-1} (13 TeV)")
    if (year=="2016"): lumi.AddText("2016, 36 fb^{-1} (13 TeV)")
    if (year=="2016pre"): lumi.AddText("2016 preVFP, 20 fb^{-1} (13 TeV)")
    if (year=="2016post"): lumi.AddText("2016 postVFP, 16 fb^{-1} (13 TeV)")
    return lumi

def add_lumi2(year):
    lowX=0.5
    lowY=0.835
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.30, lowY+0.16, "NDC")
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.SetTextSize(0.04)
    lumi.SetTextFont (   42 )
    if (year=="2018"): lumi.AddText("2018, 60 fb^{-1} (13 TeV)")
    if (year=="2017"): lumi.AddText("2017, 41 fb^{-1} (13 TeV)")
    if (year=="2016"): lumi.AddText("2016, 36 fb^{-1} (13 TeV)")
    if (year=="2016pre"): lumi.AddText("2016 preVFP, 20 fb^{-1} (13 TeV)")
    if (year=="2016post"): lumi.AddText("2016 postVFP, 16 fb^{-1} (13 TeV)")
    return lumi

def add_CMS():
    lowX=0.16
    lowY=0.835
    lumi  = ROOT.TPaveText(0.1, lowY+0.06, 0.2, lowY+0.16, "NDC")
    lumi.SetTextFont(61)
    lumi.SetTextSize(0.065)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("CMS")
    return lumi

def add_Supplementary2():
    lowX=0.4
    lowY=0.825
    lumi  = ROOT.TPaveText(0.24, lowY+0.06, 0.45, lowY+0.16, "NDC")
    lumi.SetTextFont(42)
    lumi.SetTextSize(0.04)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("Work in progress")
    return lumi

ROOT.gStyle.SetOptStat(0)
ROOT.gROOT.SetBatch(True)
ROOT.gStyle.SetPaintTextFormat("1.2e");

parser = argparse.ArgumentParser()
parser.add_argument('--year')
options = parser.parse_args()

file=ROOT.TFile("chargemisid_"+options.year+"_data.root","r")
hist=file.Get("eff")

import numpy as np
from scipy.optimize import nnls
import ROOT

##file_out = ROOT.TFile(
##    "measured_ele_chargemisid_" + options.year + ".root", "recreate"
##)
##
##x_edges = np.array([7, 25, 40, 60], dtype="float64")
##y_edges = np.array([0, 1.479, 2.5], dtype="float64")
##
### Coefficient matrix A
##A = np.array([
##    [0, 2, 0, 0, 0, 0],
##    [0, 1, 0, 0, 0, 1],
##    [0, 1, 0, 1, 0, 0],
##    [0, 1, 0, 0, 1, 0],
##    [0, 1, 1, 0, 0, 0],
##    [0, 0, 0, 1, 0, 1],
##    [0, 0, 0, 2, 0, 0],
##    [0, 0, 0, 1, 1, 0],
##    [1, 1, 0, 0, 0, 0],
##    [1, 0, 0, 0, 0, 0],
##    [1, 0, 0, 1, 0, 0],
##    [1, 0, 1, 0, 0, 0],
##    [0, 0, 1, 0, 0, 0],
##    [0, 0, 1, 1, 0, 0],
##], dtype="float64")
##
### Right-hand side b
##b = np.array(
##    [hist.GetBinContent(i) for i in range(1, 15)],
##    dtype="float64",
##)
##
### Uncertainties on b
##sigma_b = np.array(
##    [hist.GetBinError(i) for i in range(1, 15)],
##    dtype="float64",
##)
##
### -----------------------------
### Weighted NNLS
### -----------------------------
##
### Protect against zero errors
##mask = sigma_b > 0
##A = A[mask]
##b = b[mask]
##sigma_b = sigma_b[mask]
##
### Weight matrix (applied implicitly)
##W = 1.0 / sigma_b
##A_w = A * W[:, None]
##b_w = b * W
##
### Solve with non-negative constraint
##x, rnorm = nnls(A_w, b_w)
##
##print("Non-negative solution x:")
##print(x)
##
### -----------------------------
### Uncertainties via toy MC
### -----------------------------
##
##n_toys = 5000
##x_toys = np.zeros((n_toys, A.shape[1]))
##
##for i in range(n_toys):
##    b_toy = np.random.normal(b, sigma_b)
##    b_w_toy = b_toy * W
##    x_toys[i], _ = nnls(A_w, b_w_toy)
##
##sigma_x = x_toys.std(axis=0)
##
##print("Uncertainties on x:")
##print(sigma_x)

file_out=ROOT.TFile("measured_ele_chargemisid_"+options.year+".root","recreate")

x_edges = np.array([7, 25, 40, 60], dtype='float64')  # 4 bins with variable width
y_edges = np.array([0, 1.479, 2.5], dtype='float64')

import numpy as np

# -----------------------------
# Original system
# -----------------------------

A = np.array([
    [0, 2, 0, 0, 0, 0],
    [0, 1, 0, 0, 0, 1],
    [0, 1, 0, 1, 0, 0],
    [0, 1, 0, 0, 1, 0],
    [0, 1, 1, 0, 0, 0],
    [0, 0, 0, 1, 0, 1],
    [0, 0, 0, 2, 0, 0],
    [0, 0, 0, 1, 1, 0],
    [1, 1, 0, 0, 0, 0],
    [1, 0, 0, 0, 0, 0],
    [1, 0, 0, 1, 0, 0],
    [1, 0, 1, 0, 0, 0],
    [0, 0, 1, 0, 0, 0],
    [0, 0, 1, 1, 0, 0],
], dtype=float)

b = np.array(
    [hist.GetBinContent(i) for i in range(1, 15)],
    dtype=float
)

sigma_b = np.array(
    [hist.GetBinError(i) for i in range(1, 15)],
    dtype=float
)

cov_b = np.diag(sigma_b**2)

# -----------------------------
# 1. Solve direct parameters
# -----------------------------

row_x1 = 0   # [0, 2, 0, 0, 0, 0]
row_x3 = 6   # [0, 0, 0, 2, 0, 0]

x1 = b[row_x1] / 2.0
x3 = b[row_x3] / 2.0

sigma_x1 = sigma_b[row_x1] / 2.0
sigma_x3 = sigma_b[row_x3] / 2.0

# -----------------------------
# 2. Subtract known contributions
# -----------------------------

b_mod = b - A[:, 1] * x1 - A[:, 3] * x3

# Covariance propagation for b_mod
J = np.eye(len(b))
J[:, row_x1] -= A[:, 1] / 2.0
J[:, row_x3] -= A[:, 3] / 2.0

cov_b_mod = J @ cov_b @ J.T

# -----------------------------
# 3. Reduce system
# -----------------------------

rows_to_remove = [row_x1, row_x3]
cols_to_remove = [1, 3]

A_red = np.delete(A, rows_to_remove, axis=0)
A_red = np.delete(A_red, cols_to_remove, axis=1)

b_red = np.delete(b_mod, rows_to_remove)
cov_b_red = np.delete(
    np.delete(cov_b_mod, rows_to_remove, axis=0),
    rows_to_remove,
    axis=1
)

# -----------------------------
# 4. Least squares + covariance
# -----------------------------

x_red, _, _, _ = np.linalg.lstsq(A_red, b_red, rcond=None)

ATA_inv = np.linalg.inv(A_red.T @ A_red)
C_x_red = ATA_inv @ (A_red.T @ cov_b_red @ A_red) @ ATA_inv

sigma_x_red = np.sqrt(np.diag(C_x_red))

# -----------------------------
# 5. Reconstruct full solution
# -----------------------------

x = np.zeros(6)
sigma_x = np.zeros(6)

x[1] = x1
x[3] = x3
sigma_x[1] = sigma_x1
sigma_x[3] = sigma_x3

remaining_indices = [0, 2, 4, 5]
for i, idx in enumerate(remaining_indices):
    x[idx] = x_red[i]
    sigma_x[idx] = sigma_x_red[i]

print("Solution x:")
print(x)

print("Uncertainties sigma_x:")
print(sigma_x)

####A = np.array([[0, 2, 0, 0, 0, 0],
####              [0, 1, 0, 0, 0, 1],
####              [0, 1, 0, 1, 0, 0],
####              [0, 1, 0, 0, 1, 0],
####              [0, 1, 1, 0, 0, 0],
####              [0, 0, 0, 1, 0, 1],
####              [0, 0, 0, 2, 0, 0],
####              [0, 0, 0, 1, 1, 0],
####              [1, 1, 0, 0, 0, 0],
####              [1, 0, 0, 0, 0, 0],
####              [1, 0, 0, 1, 0, 0],
####              [1, 0, 1, 0, 0, 0],
####              [0, 0, 1, 0, 0, 0],
####              [0, 0, 1, 1, 0, 0]])
####
##### Define the right-hand side vector b
####b = np.array([hist.GetBinContent(1), hist.GetBinContent(2), hist.GetBinContent(3), hist.GetBinContent(4), hist.GetBinContent(5), hist.GetBinContent(6), hist.GetBinContent(7), hist.GetBinContent(8), hist.GetBinContent(9), hist.GetBinContent(10), hist.GetBinContent(11), hist.GetBinContent(12), hist.GetBinContent(13), hist.GetBinContent(14)])
####
##### Define the uncertainties (standard deviations) on b
####sigma_b = np.array([hist.GetBinError(1), hist.GetBinError(2), hist.GetBinError(3), hist.GetBinError(4), hist.GetBinError(5), hist.GetBinError(6), hist.GetBinError(7), hist.GetBinError(8), hist.GetBinError(9), hist.GetBinError(10), hist.GetBinError(11), hist.GetBinError(12), hist.GetBinError(13), hist.GetBinError(14)])  # example uncertainties on b
####
##### Solve the least squares problem
####x, residuals, rank, s = np.linalg.lstsq(A, b, rcond=None)
####
##### Calculate the covariance matrix of the solution
##### Step 1: Compute A^T A
####ATA_inv = np.linalg.inv(A.T @ A)
####
##### Step 2: Compute the variance of b (assuming independent errors in b)
####sigma_b_sq = sigma_b ** 2
##### Diagonal covariance matrix for b
####cov_b = np.diag(sigma_b_sq)
####
##### Step 3: Covariance matrix of the solution x
####C_x = ATA_inv @ (A.T @ cov_b @ A) @ ATA_inv
####
##### The uncertainties on x are the square root of the diagonal elements of C_x
####sigma_x = np.sqrt(np.diag(C_x))
####
##### Output the results
####print("Solution (x):", x)
####print("Uncertainties on x:", sigma_x)

result=ROOT.TH2F("e_chargemisid","e_chargemisid",len(x_edges) - 1, x_edges,  len(y_edges) - 1, y_edges)

result.SetBinContent(1,1,x[5])
result.SetBinContent(1,2,x[4])
result.SetBinContent(2,1,x[3])
result.SetBinContent(2,2,x[2])
result.SetBinContent(3,1,x[1])
result.SetBinContent(3,2,x[0])

result.SetBinError(1,1,sigma_x[5])
result.SetBinError(1,2,sigma_x[4])
result.SetBinError(2,1,sigma_x[3])
result.SetBinError(2,2,sigma_x[2])
result.SetBinError(3,1,sigma_x[1])
result.SetBinError(3,2,sigma_x[0])

result.SetTitle("")

#file_out.cd()
#result.Write()
#file_out.Close()

c1=ROOT.TCanvas("canvas","",0,0,800,600)
c1.cd()
c1.SetRightMargin(0.2)
result.SetTitle("")
result.SetMarkerStyle(20)
result.SetMarkerColor(1)
result.SetLineColor(1)
result.GetXaxis().SetTitle("p_{T}(e) (GeV)")
result.GetYaxis().SetTitle("|#eta(e)|")
result.GetZaxis().SetTitle("e charge misID probability")
result.GetXaxis().SetTitleSize(0.05)
result.GetYaxis().SetTitleSize(0.05)
result.GetZaxis().SetTitleSize(0.05)
result.GetXaxis().SetTitleOffset(0.81)
result.GetYaxis().SetTitleOffset(0.85)
result.GetZaxis().SetTitleOffset(1.2)
result.SetMarkerSize(2)
result.Draw("COLZH ERROR TEXT45")
lumi=add_lumi2(options.year)
lumi.Draw("same")
cms=add_CMS()
cms.Draw("same")
sup=add_Supplementary2()
sup.Draw("same")
c1.SaveAs("plots/plots_chargemisid_"+options.year+"/chargemisid_"+options.year+".pdf")
c1.SaveAs("plots/plots_chargemisid_"+options.year+"/chargemisid_"+options.year+".png")

c1.SetRightMargin(0.1)
c1.SetBottomMargin(0.2)
hist.GetXaxis().SetBinLabel(1,"BH_BH")
hist.GetXaxis().SetBinLabel(2,"BH_BL")
hist.GetXaxis().SetBinLabel(3,"BH_BM")
hist.GetXaxis().SetBinLabel(4,"BH_EL")
hist.GetXaxis().SetBinLabel(5,"BH_EM")
hist.GetXaxis().SetBinLabel(6,"BM_BL")
hist.GetXaxis().SetBinLabel(7,"BM_BM")
hist.GetXaxis().SetBinLabel(8,"BM_EL")
hist.GetXaxis().SetBinLabel(9,"EH_BH")
hist.GetXaxis().SetBinLabel(10,"EH_BL")
hist.GetXaxis().SetBinLabel(11,"EH_BM")
hist.GetXaxis().SetBinLabel(12,"EH_EM")
hist.GetXaxis().SetBinLabel(13,"EM_BL")
hist.GetXaxis().SetBinLabel(14,"EM_BM")
hist.GetXaxis().SetLabelSize(0.06)
hist.GetXaxis().LabelsOption("v")
hist.GetYaxis().SetTitle("r")
hist.SetTitle("")
hist.SetLineColor(1)
hist.SetMarkerColor(1)
hist.Draw("e")
lumi.Draw("same")
cms.Draw("same")
sup.Draw("same")
c1.SaveAs("plots/plots_chargemisid_"+options.year+"/r_chargemisid_"+options.year+".pdf")
c1.SaveAs("plots/plots_chargemisid_"+options.year+"/r_chargemisid_"+options.year+".png")

file_out.cd()
result.Write()
#file_out.Close()
