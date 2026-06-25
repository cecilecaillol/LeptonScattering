#!/usr/bin/env python
import ROOT
import re
import argparse
from array import array
import ctypes

def add_lumi(run):
    lowX=0.6
    lowY=0.83
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.30, lowY+0.16, "NDC")
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.SetTextSize(0.07)
    lumi.SetTextFont (   42 )
    if run=="run2": lumi.AddText("138 fb^{#minus1} (13 TeV)")
    #elif run=="run3": lumi.AddText("283 fb^{#minus1} (13.6 TeV)")
    #elif run=="run23": lumi.AddText("421 fb^{#minus1} (13-13.6 TeV)")
    elif run=="run3": lumi.AddText("306 fb^{#minus1} (13.6 TeV)")
    elif run=="run23": lumi.AddText("446 fb^{#minus1} (13-13.6 TeV)")
    return lumi

def add_CMS():
    lowX=0.21
    lowY=0.70
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.15, lowY+0.16, "NDC")
    lumi.SetTextFont(62)
    lumi.SetTextSize(0.08)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("CMS")
    return lumi

def add_Preliminary():
    lowX=0.21
    lowY=0.6
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.15, lowY+0.16, "NDC")
    lumi.SetTextFont(52)
    lumi.SetTextSize(0.06)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("Preliminary")
    lumi.AddText("")
    return lumi

def add_Supplementary():
    lowX=0.21
    lowY=0.6
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.15, lowY+0.16, "NDC")
    lumi.SetTextFont(52)
    lumi.SetTextSize(0.06)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("Supplementary")
    lumi.AddText("")
    return lumi

def make_legend():
        output = ROOT.TLegend(0.4, 0.6, 0.92, 0.86, "", "brNDC")
        output.SetNColumns(2)
        output.SetLineWidth(0)
        output.SetLineStyle(0)
        output.SetFillStyle(0)
        output.SetBorderSize(0)
        output.SetTextFont(62)
        return output

def make_legend_sub():
        output = ROOT.TLegend(0.26, 0.82, 0.9, 0.92, "", "brNDC")
        output.SetNColumns(3)
        output.SetLineWidth(0)
        output.SetLineStyle(0)
        output.SetFillStyle(0)
        output.SetBorderSize(0)
        output.SetTextFont(62)
        return output

ROOT.gStyle.SetOptStat(0)
ROOT.gROOT.SetBatch(True)

c=ROOT.TCanvas("canvas","",0,0,800,800)
c.cd()

file=ROOT.TFile("postfit_extended.root","r")

adapt=ROOT.gROOT.GetColor(12)
new_idx=ROOT.gROOT.GetListOfColors().GetSize() + 1
trans=ROOT.TColor(new_idx, adapt.GetRed(), adapt.GetGreen(),adapt.GetBlue(), "",0.5)

categories=["run2_emuSS_nt0_prefit","run2_emuSS_nt1SS_prefit","run2_emuSS_nt1OS_prefit","run2_emuSS_nt2_prefit","run2_mumuSS_nt0_prefit","run2_mumuSS_nt1SS_prefit","run2_mumuSS_nt1OS_prefit","run2_mumuSS_nt2_prefit","run2_mmm_prefit","run2_WZCR_eem_prefit","run2_WZCR_emm_prefit","run2_WZCR_mmm_prefit","run2_ZGCR_emm_prefit",
        "run3_emuSS_nt0_prefit","run3_emuSS_nt1SS_prefit","run3_emuSS_nt1OS_prefit","run3_emuSS_nt2_prefit","run3_mumuSS_nt0_prefit","run3_mumuSS_nt1SS_prefit","run3_mumuSS_nt1OS_prefit","run3_mumuSS_nt2_prefit","run3_mmm_prefit","run3_WZCR_eem_prefit","run3_WZCR_emm_prefit","run3_WZCR_mmm_prefit","run3_ZGCR_emm_prefit",
        "run23_WZCR_eem_prefit","run23_WZCR_emm_prefit","run23_WZCR_mmm_prefit","run23_ZGCR_emm_prefit",
        "run23_emuSS_nt0_prefit","run23_emuSS_nt1OS_prefit","run23_emuSS_nt1SS_prefit","run23_emuSS_nt2_prefit","run23_mmm_prefit","run23_mumuSS_nt0_prefit","run23_mumuSS_nt1OS_prefit","run23_mumuSS_nt1SS_prefit","run23_mumuSS_nt2_prefit",
        "run2_emuSS_prefit","run3_emuSS_prefit","run23_emuSS_prefit","run2_mumuSS_prefit","run3_mumuSS_prefit","run23_mumuSS_prefit",
        "run2_inclusive_prefit","run3_inclusive_prefit","run23_inclusive_prefit"]
name=["run2_emuSS_nt0_prefit","run2_emuSS_nt1SS_prefit","run2_emuSS_nt1OS_prefit","run2_emuSS_nt2_prefit","run2_mumuSS_nt0_prefit","run2_mumuSS_nt1SS_prefit","run2_mumuSS_nt1OS_prefit","run2_mumuSS_nt2_prefit","run2_mmm_prefit","run2_WZCR_eem_prefit","run2_WZCR_emm_prefit","run2_WZCR_mmm_prefit","run2_ZGCR_emm_prefit",
        "run3_emuSS_nt0_prefit","run3_emuSS_nt1SS_prefit","run3_emuSS_nt1OS_prefit","run3_emuSS_nt2_prefit","run3_mumuSS_nt0_prefit","run3_mumuSS_nt1SS_prefit","run3_mumuSS_nt1OS_prefit","run3_mumuSS_nt2_prefit","run3_mmm_prefit","run3_WZCR_eem_prefit","run3_WZCR_emm_prefit","run3_WZCR_mmm_prefit","run3_ZGCR_emm_prefit",
"run23_WZCR_eem_prefit","run23_WZCR_emm_prefit","run23_WZCR_mmm_prefit","run23_ZGCR_emm_prefit",
"run23_emuSS_nt0_prefit","run23_emuSS_nt1OS_prefit","run23_emuSS_nt1SS_prefit","run23_emuSS_nt2_prefit","run23_mmm_prefit","run23_mumuSS_nt0_prefit","run23_mumuSS_nt1OS_prefit","run23_mumuSS_nt1SS_prefit","run23_mumuSS_nt2_prefit",
"run2_emuSS_prefit","run3_emuSS_prefit","run23_emuSS_prefit","run2_mumuSS_prefit","run3_mumuSS_prefit","run23_mumuSS_prefit",
"run2_inclusive_prefit","run3_inclusive_prefit","run23_inclusive_prefit"
]
title=["|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}",
        "|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}",
        "|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}",
        "|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}",
        "|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}",
        "|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}","|#Sigma#vec{p_{T}}| / #Sigmap_{T}"]
ncat=15*2 + 4 + 11 + 6 + 3

for i in range (0,ncat):
   print(categories[i])
   Data=file.Get(categories[i]).Get("data_obs")
   if not "ZZ" in categories[i]: WZ=file.Get(categories[i]).Get("WZ3LNu")
   ZZ=file.Get(categories[i]).Get("ZZ4L")
   WZ.Add(ZZ)
   if not "ZZ" in categories[i]: Rare=file.Get(categories[i]).Get("VVV")
   if "mumuSS_nt" in categories[i]: #FIXME
       Rare=WZ.Clone()
       Rare.Scale(0.0)
   if not "ZZ" in categories[i]: Nonprompt=file.Get(categories[i]).Get("nonprompt")
   if ("inclusive" in categories[i] or "em" in categories[i]) and not "ZZ" in categories[i]: VG=file.Get(categories[i]).Get("VG")
   signal=ZZ.Clone()
   signal.Scale(0.0)
   if "CR" not in categories[i]: signal=file.Get(categories[i]).Get("signal")
   Total=file.Get(categories[i]).Get("TotalBkg").Clone()
   Sig = file.Get(categories[i]).Get("TotalSig").Clone()
   Total.Add(Sig)
   Bkg=file.Get(categories[i]).Get("TotalBkg").Clone()

   Data.GetXaxis().SetTitle("")
   Data.GetXaxis().SetTitleSize(0)
   Data.GetXaxis().SetNdivisions(505)
   Data.GetYaxis().SetLabelFont(42)
   Data.GetYaxis().SetLabelOffset(0.01)
   Data.GetYaxis().SetLabelSize(0.06)
   Data.GetYaxis().SetTitleSize(0.08)
   Data.GetYaxis().SetTitleOffset(1.1)
   Data.SetTitle("")
   Data.GetYaxis().SetTitle("Events")

   #blind
   if not "CR" in categories[i]:
     for k in range(1,5):
         Data.SetBinContent(k,0.0)
         Data.SetBinError(k,0.0)

   WZ.SetFillColor(ROOT.TColor.GetColor("#5790fc"))
   if "ZGCR" not in categories[i]: Rare.SetFillColor(ROOT.TColor.GetColor("#9c9ca1"))
   if not VG or VG.Integral()==0: 
       VG=WZ.Clone()
       VG.Scale(0.0)
   if ("inclusive" in categories[i] or "em" in categories[i]) and not "ZZ" in categories[i]: VG.SetFillColor(ROOT.TColor.GetColor("#964a8b"))
   if "CR" in categories[i]:
       Nonprompt=WZ.Clone()
       Nonprompt.Scale(0.0)
   else: Nonprompt.SetFillColor(ROOT.TColor.GetColor("#f89c20"))

   Data.SetMarkerStyle(20)
   Data.SetMarkerSize(1)
   if ("inclusive" in categories[i] or "em" in categories[i]) and not "ZZ" in categories[i]: VG.SetLineColor(1)
   if not "ZZ" in categories[i]: Nonprompt.SetLineColor(1)
   if not "ZZ" in categories[i] and not "ZG" in categories[i]: Rare.SetLineColor(1)
   #ZZ.SetLineColor(1)
   WZ.SetLineColor(1)
   Data.SetLineColor(1)
   Data.SetLineWidth(2)

   #signal.SetLineColor(1)
   #signal.SetLineWidth(3)
   #signal.SetLineStyle(2)
   signal.SetFillColor(ROOT.TColor.GetColor("#e42536"))
   signal.SetLineColor(1)

   stack=ROOT.THStack("stack","stack")
   stack.Add(WZ)
   if ("inclusive" in categories[i] or "em" in categories[i]) and not "ZZ" in categories[i]: stack.Add(VG)
   if not "ZZ" in categories[i] and not "ZG" in categories[i]: stack.Add(Rare)
   if not "ZZ" in categories[i] and not "ZG" in categories[i]: stack.Add(Nonprompt)
   stack.Add(signal)

   errorBand = Total.Clone()
   errorBand.SetMarkerSize(0)
   errorBand.SetFillColor(new_idx)
   errorBand.SetFillStyle(3001)
   errorBand.SetLineWidth(1)
   errorBand.SetLineColor(1)

   errorBandBkg = Bkg.Clone()
   errorBandBkg.SetMarkerSize(0)
   errorBandBkg.SetFillColor(new_idx)
   errorBandBkg.SetFillStyle(3001)
   errorBandBkg.SetLineWidth(1)
   errorBandBkg.SetLineColor(1)

   pad1 = ROOT.TPad("pad1","pad1",0,0.35,1,1)
   pad1.Draw()
   pad1.cd()
   pad1.SetFillColor(0)
   pad1.SetBorderMode(0)
   pad1.SetBorderSize(10)
   pad1.SetTickx(1)
   pad1.SetTicky(1)
   pad1.SetLeftMargin(0.18)
   pad1.SetRightMargin(0.05)
   pad1.SetTopMargin(0.122)
   pad1.SetBottomMargin(0.026)
   pad1.SetFrameFillStyle(0)
   pad1.SetFrameLineStyle(0)
   pad1.SetFrameBorderMode(0)
   pad1.SetFrameBorderSize(10)

   Data.GetXaxis().SetLabelSize(0)
   if "inclusive" in categories[i]: Data.SetMaximum(max(Data.GetMaximum()*1.6,errorBand.GetMaximum()*1.6))
   else: Data.SetMaximum(max(Data.GetMaximum()*2.05,errorBand.GetMaximum()*2.05))
   Data.SetMinimum(0.0)
   Data.Draw("e")
   stack.Draw("histsame")
   errorBand.Draw("e2same")
   Data.Draw("esame")
   #if "CR" not in categories[i]: signal.Draw("histsame")

   legende=make_legend()
   legende.AddEntry(Data,"Observed ","elp")
   legende.AddEntry(WZ,"VV","f")
   #legende.AddEntry(Rare,"Rare","f")
   if ("inclusive" in categories[i] or "em" in categories[i]) and not "ZZ" in categories[i]: legende.AddEntry(VG,"V#gamma ","f")
   if not "ZZ" in categories[i] and not "CR" in categories[i]: legende.AddEntry(Nonprompt,"Nonprompt ","f")
   if "CR" not in categories[i]: legende.AddEntry(signal,"ll scattering","f")
   legende.AddEntry(errorBand,"Uncertainty ","f")
   legende.Draw()

   l1=add_lumi("run2")
   if "run3" in name[i]: l1=add_lumi("run3")
   if "run23" in name[i]: l1=add_lumi("run23")
   l1.Draw("same")
   l2=add_CMS()
   l2.Draw("same")
   l3=add_Preliminary()
   if "run23_inclusive" not in categories[i]: l3=add_Supplementary()
   l3.Draw("same")

   lowX=0.16
   lowY=0.83
   lumi1  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.30, lowY+0.16, "NDC")
   lumi1.SetBorderSize(   0 )
   lumi1.SetFillStyle(    0 )
   lumi1.SetTextAlign(   12 )
   lumi1.SetTextColor(    1 )
   lumi1.SetTextSize(0.07)
   lumi1.SetTextFont (   42 )
   #if "emuSS" in name[i]: lumi1.AddText("SS e#mu")
   #elif "mumuSS" in name[i]: lumi1.AddText("SS #mu#mu")
   if "emuSS_nt0" in name[i]: lumi1.AddText("SS e#mu + 0 track")
   elif "emuSS_nt1SS" in name[i]: lumi1.AddText("SS e#mu + 1 SS track")
   elif "emuSS_nt1OS" in name[i]: lumi1.AddText("SS e#mu + 1 OS track")
   elif "emuSS_nt2" in name[i]: lumi1.AddText("SS e#mu + 2 tracks")
   elif "mumuSS_nt0" in name[i]: lumi1.AddText("SS #mu#mu + 0 track")
   elif "mumuSS_nt1SS" in name[i]: lumi1.AddText("SS #mu#mu + 1 SS track")
   elif "mumuSS_nt1OS" in name[i]: lumi1.AddText("SS #mu#mu + 1 OS track")
   elif "mumuSS_nt2" in name[i]: lumi1.AddText("SS #mu#mu + 2 tracks")
   elif "mmm" in name[i]: lumi1.AddText("3#mu")
   elif "WZCR_eem" in name[i]: lumi1.AddText("WZ CR, ee#mu")
   elif "WZCR_emm" in name[i]: lumi1.AddText("WZ CR, e#mu#mu")
   elif "WZCR_mmm" in name[i]: lumi1.AddText("WZ CR, 3#mu")
   elif "ZZCR_eemm" in name[i]: lumi1.AddText("ZZ CR, 2e2#mu")
   elif "ZZCR_mmmm" in name[i]: lumi1.AddText("ZZ CR, 4#mu")
   elif "ZGCR_eem" in name[i]: lumi1.AddText("Z#gamma CR, ee#mu")
   elif "ZGCR_emm" in name[i]: lumi1.AddText("Z#gamma CR, e#mu#mu")
   elif "inclusive" in name[i]: lumi1.AddText("All SRs")
   lumi1.Draw("same")
 
   pad1.RedrawAxis()

   c.cd()
   pad2 = ROOT.TPad("pad2","pad2",0,0,1,0.35);
   pad2.SetTopMargin(0.05);
   pad2.SetBottomMargin(0.35);
   pad2.SetLeftMargin(0.18);
   pad2.SetRightMargin(0.05);
   pad2.SetTickx(1)
   pad2.SetTicky(1)
   pad2.Draw()
   pad2.cd()

   h1=Data.Clone()
   h1.SetMarkerStyle(20)
   h2=Sig.Clone()
   h2.SetLineColor(ROOT.TColor.GetColor("#e42536"))
   h2.SetFillColor(0)
   h2.SetLineWidth(3)
   h3=errorBandBkg.Clone()
   hwoE=errorBand.Clone()
   hwoEBkg=errorBandBkg.Clone()
   for iii in range (1,hwoE.GetSize()-1):
     hwoE.SetBinError(iii,0)
     hwoEBkg.SetBinError(iii,0)
   h3.Sumw2()
   h1.Sumw2()
   h2.Sumw2()
   h1.SetStats(0)
   h1.Add(hwoEBkg,-1)
   h3.Add(hwoEBkg,-1)
   h1.GetXaxis().SetTitle(title[i])
   h1.GetXaxis().SetLabelSize(0.08)
   h1.GetYaxis().SetLabelSize(0.08)
   h1.GetYaxis().SetTitle("Events - Bkg.")
   h1.GetXaxis().SetNdivisions(505)
   h1.GetYaxis().SetNdivisions(505)

   h1.GetXaxis().SetTitleSize(0.15)
   h1.GetYaxis().SetTitleSize(0.15)
   h1.GetYaxis().SetTitleOffset(0.56)
   h1.GetXaxis().SetTitleOffset(1.04)
   h1.GetXaxis().SetLabelSize(0.11)
   h1.GetYaxis().SetLabelSize(0.11)
   h1.GetXaxis().SetTitleFont(42)
   h1.GetYaxis().SetTitleFont(42)

   h1.SetMaximum(Sig.GetMaximum()*1.5)
   h1.SetMinimum(-15.0)

   h1.Draw("e0p")
   h3.Draw("e2same")
   h2.Draw("histsame")
   h1.Draw("e0psame")

   legende2=make_legend_sub()
   legende2.AddEntry(h1,"Obs. - bkg. ","elp")
   legende2.AddEntry(h3,"Bkg. unc.","f")
   legende2.AddEntry(h2,"ll scattering","l")
   legende2.Draw("same")

   ROOT.gPad.RedrawAxis()

   c.cd()

   pad1.Draw()

   ROOT.gPad.RedrawAxis()

   c.Modified()

   c.SaveAs("plots_bkgsub/"+name[i]+".pdf")
   c.SaveAs("plots_bkgsub/"+name[i]+".png")

