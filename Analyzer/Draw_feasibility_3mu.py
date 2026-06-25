#!/usr/bin/env python
import ROOT
import re
import argparse
from array import array

is_datadriven=1

def add_lumi(year):
    lowX=0.55
    lowY=0.825
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.30, lowY+0.16, "NDC")
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.SetTextSize(0.06)
    lumi.SetTextFont (   42 )
    if (year=="2024"): lumi.AddText("2024, 109 fb^{-1} (13.6 TeV)")
    elif (year=="2025"): lumi.AddText("2025, 111 fb^{-1} (13.6 TeV)")
    elif (year=="2026"): lumi.AddText("2026, 25.8 fb^{-1} (13.6 TeV)")
    elif (year=="2023-preBPix"): lumi.AddText("2023, 18 fb^{-1} (13.6 TeV)")
    elif (year=="2023-postBPix"): lumi.AddText("2023BPix, 9.7 fb^{-1} (13.6 TeV)")
    elif (year=="2022-preEE"): lumi.AddText("2022, 8.0 fb^{-1} (13.6 TeV)")
    elif (year=="2022-postEE"): lumi.AddText("2022EE, 27 fb^{-1} (13.6 TeV)")
    elif (year=="2018"): lumi.AddText("2018, 60 fb^{-1} (13 TeV)")
    elif (year=="2017"): lumi.AddText("2017, 41 fb^{-1} (13 TeV)")
    elif (year=="2016"): lumi.AddText("2016, 36 fb^{-1} (13 TeV)")
    elif (year=="2016-preVFP"): lumi.AddText("2016 preVFP, 19 fb^{-1} (13 TeV)")
    elif (year=="2016-postVFP"): lumi.AddText("2016 postVFP, 16 fb^{-1} (13 TeV)")
    elif (year=="run2"): lumi.AddText("Run-2, 138 fb^{-1} (13 TeV)")
    #elif (year=="run3"): lumi.AddText("Run-3, 283 fb^{-1} (13.6 TeV)")
    elif (year=="run3"): lumi.AddText("Run-3, 309 fb^{-1} (13.6 TeV)")
    return lumi

def add_CMS():
    lowX=0.16
    lowY=0.825
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.15, lowY+0.16, "NDC")
    lumi.SetTextFont(61)
    lumi.SetTextSize(0.08)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("CMS")
    return lumi

def add_Preliminary():
    lowX=0.18
    lowY=0.825
    lumi  = ROOT.TPaveText(lowX, lowY+0.06, lowX+0.15, lowY+0.16, "NDC")
    lumi.SetTextFont(52)
    lumi.SetTextSize(0.06)
    lumi.SetBorderSize(   0 )
    lumi.SetFillStyle(    0 )
    lumi.SetTextAlign(   12 )
    lumi.SetTextColor(    1 )
    lumi.AddText("Work in progress")
    return lumi

def make_legend():
        output = ROOT.TLegend(0.4, 0.5, 0.92, 0.86, "", "brNDC")
        output.SetNColumns(2)
        output.SetLineWidth(0)
        output.SetLineStyle(0)
        output.SetFillStyle(0)
        output.SetBorderSize(0)
        output.SetTextFont(62)
        return output

def make_legend2():
        output = ROOT.TLegend(0.45, 0.6, 0.92, 0.86, "", "brNDC")
        output.SetNColumns(2)
        output.SetLineWidth(0)
        output.SetLineStyle(0)
        output.SetFillStyle(0)
        output.SetBorderSize(0)
        output.SetTextFont(62)
        return output

ROOT.gStyle.SetOptStat(0)
ROOT.gROOT.SetBatch(True)

parser = argparse.ArgumentParser()
parser.add_argument('--year', '-y', default=None, help='Output name')
args = parser.parse_args()


c=ROOT.TCanvas("canvas","",0,0,800,800)
c.cd()
c.SetLogy()

file=ROOT.TFile("datacards/datacard_feasibility_3mu_"+args.year+".root","r")

sf=1.0

adapt=ROOT.gROOT.GetColor(12)
new_idx=ROOT.gROOT.GetListOfColors().GetSize() + 1
trans=ROOT.TColor(new_idx, adapt.GetRed(), adapt.GetGreen(),adapt.GetBlue(), "",0.5)

categories=["mm3l_0","mm3l_1","mm3l_2","mm3l_3","mm3l_4","mm3l_5","mm3l_6","mm3l_7","mm3l_8"]
name=["ntracks","extraept","extramupt","eeta","mueta","deltaR","ptbalance","ptbalance_high","ptbalance_low"]
title=["N_{tracks}","Extra e p_{T} (GeV)","Extra #mu p_{T} (GeV)","e #eta","#mu #eta","#DeltaR(e,#mu)","|#Sigma #vec{p_{T}}| / #Sigma p_{T}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}"]
#name=["ptbalance_extramu_ntracks1or2","ptbalance_extramu_ntracksgeq3","ntracks_extramu_ptbalancelt0p1","ntracks_extramu_ptbalancegt0p1","ptbalance_extrael_ntracks1or2or3","ptbalance_extrael_ntracksgeq4","ntracks_extrael_ptbalancelt0p1","ntracks_extrael_ptbalancegt0p1","ptbalance_extrael_ntracksgt5"]
#title=["|#Sigma #vec{p_{T}}| / #Sigma p_{T}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}","N_{tracks}","N_{tracks}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}","N_{tracks}","N_{tracks}","|#Sigma #vec{p_{T}}| / #Sigma p_{T}"]
ncat=9

for i in range (0,ncat):
   Data=file.Get(categories[i]).Get("data_obs")
   Nonprompt=file.Get(categories[i]).Get("nonprompt")
   WZ=file.Get(categories[i]).Get("WZ3LNu")
   ZZ=file.Get(categories[i]).Get("ZZ4L")
   Rare=file.Get(categories[i]).Get("VVV")
   #Rare.Add(file.Get(categories[i]).Get("TTV"))
   #ZG=file.Get(categories[i]).Get("VG")
   sig=file.Get(categories[i]).Get("signal")
   #ZG.Scale(1.4)
   #DY.Scale(0.0)

   Data.GetXaxis().SetTitle("")
   Data.GetXaxis().SetTitleSize(0)
   Data.GetXaxis().SetNdivisions(505)
   Data.GetYaxis().SetLabelFont(42)
   Data.GetYaxis().SetLabelOffset(0.01)
   Data.GetYaxis().SetLabelSize(0.06)
   Data.GetYaxis().SetTitleSize(0.075)
   Data.GetYaxis().SetTitleOffset(1.04)
   Data.SetTitle("")
   Data.GetYaxis().SetTitle("Events/bin")
   Data.SetMinimum(0.0)


   #if "ntracks" in name[i] or ("ptbalance" in name[i] and "Nt0" in name[i]) or ("ptbalance" in name[i] and "Nt1" in name[i]): # blind
   #   if "geq" not in name[i] and "gt" not in name[i] and "ZG" not in name[i]:
   #      for k in range(0,3):
   #         Data.SetBinContent(k,0.0)
   #         Data.SetBinError(k,0.0)

   for k in range(0,4):
            Data.SetBinContent(k,0.0)
            Data.SetBinError(k,0.0)

   WZ.SetFillColor(ROOT.TColor.GetColor("#5790fc"))
   Rare.SetFillColor(ROOT.TColor.GetColor("#9c9ca1"))
   ZZ.SetFillColor(ROOT.TColor.GetColor("#7a21dd"))
   #ZG.SetFillColor(ROOT.TColor.GetColor("#e42536"))
   #DY.SetFillColor(ROOT.TColor.GetColor("#964a8b"))
   Nonprompt.SetFillColor(ROOT.TColor.GetColor("#f89c20"))
   sig.SetLineColor(1)
   #sig.SetLineStyle(3)
   sig.SetLineWidth(3)

   Data.SetMarkerStyle(20)
   Data.SetMarkerSize(1)
   #ZG.SetLineColor(1)
   WZ.SetLineColor(1)
   ZZ.SetLineColor(1)
   #DY.SetLineColor(1)
   Rare.SetLineColor(1)
   Nonprompt.SetLineColor(1)
   Data.SetLineColor(1)
   Data.SetLineWidth(2)

   stack=ROOT.THStack("stack","stack")
   stack.Add(WZ)
   stack.Add(ZZ)
   stack.Add(Rare)
   #stack.Add(ZG)
   #stack.Add(DY)
   stack.Add(Nonprompt)

   errorBand = WZ.Clone()
   #errorBand.Add(ZG)
   #errorBand.Add(DY)
   errorBand.Add(ZZ)
   errorBand.Add(Rare)
   errorBand.Add(Nonprompt)

   errorBand.SetMarkerSize(0)
   errorBand.SetFillColor(new_idx)
   errorBand.SetFillStyle(3001)
   errorBand.SetLineWidth(1)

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
   #pad1.SetLogy()

   Data.GetXaxis().SetLabelSize(0)
   Data.SetMaximum(max(sf*1.3*sig.GetMaximum(),max(Data.GetMaximum()*1.5,errorBand.GetMaximum()*1.5)))
   Data.SetMinimum(0.0)
   if "ntracks_extramu_ptbalance" in name[i] or "ntracks_extrael_ptbalance" in name[i]:
      pad1.SetLogy()
      Data.SetMinimum(0.001)
      Data.SetMaximum(10*Data.GetMaximum())
   Data.Draw("e")
   stack.Draw("histsame")
   errorBand.Draw("e2same")
   Data.Draw("esame")
   sig.Scale(sf)
   sig.Draw("histsame")


   legende=make_legend()
   if "inverted" in name[i]:
      legende=make_legend2()
   legende.AddEntry(Data,"Observed","elp")
   #legende.AddEntry(ZG,"Z#gamma","f")
   legende.AddEntry(WZ,"WZ","f")
   legende.AddEntry(ZZ,"ZZ","f")
   legende.AddEntry(Rare,"Rare","f")
   #legende.AddEntry(DY,"DY","f")
   legende.AddEntry(Nonprompt,"Non-prompt","f")
   legende.AddEntry(errorBand,"Uncertainty","f")
   legende.AddEntry(sig,"Signal x "+str(int(sf)),"l")
   legende.Draw()

   l1=add_lumi(args.year)
   l1.Draw("same")
   l2=add_CMS()
   #l2.Draw("same")
   l3=add_Preliminary()
   l3.Draw("same")

   lowX4=0.2
   lowY4=0.65
   lumi4  = ROOT.TPaveText(lowX4, 0.63, lowX4+0.30, 0.85, "NDC")
   lumi4.SetBorderSize(   0 )
   lumi4.SetFillStyle(    0 )
   lumi4.SetTextAlign(   12 )
   lumi4.SetTextColor(    1 )
   lumi4.SetTextSize(0.06)
   lumi4.SetTextFont (   42 )
   #lumi4.Draw("same")

   lumi5  = ROOT.TPaveText(0.2, 0.75, 0.4, 0.8, "NDC")
   lumi5.SetTextFont(42)
   lumi5.SetTextSize(0.06)
   lumi5.SetBorderSize(   0 )
   lumi5.SetFillStyle(    0 )
   lumi5.SetTextAlign(   12 )
   lumi5.SetTextColor(    1 )
   if args.year=="2018": lumi5.AddText("S = %.2f"%(sig.Integral()))
   if args.year=="2018": lumi5.Draw("same")

 
   pad1.RedrawAxis()

   c.cd()
   pad2 = ROOT.TPad("pad2","pad2",0,0,1,0.35);
   pad2.SetTopMargin(0.05);
   pad2.SetBottomMargin(0.35);
   pad2.SetLeftMargin(0.18);
   pad2.SetRightMargin(0.05);
   pad2.SetTickx(1)
   pad2.SetTicky(1)
   pad2.SetGridx()
   pad2.SetGridy()
   pad2.Draw()
   pad2.cd()
   h1=Data.Clone()
   h1.SetMaximum(1.5)
   h1.SetMinimum(0.5)
   if "mvis_nt" in name[i]:
     h1.SetMaximum(2.0)
     h1.SetMinimum(0.0)
   h1.SetMarkerStyle(20)
   h3=errorBand.Clone()
   hwoE=errorBand.Clone()
   for iii in range (1,hwoE.GetSize()-1):
     hwoE.SetBinError(iii,0)
   h3.Sumw2()
   h1.Sumw2()
   h1.SetStats(0)
   if args.year=="2018": sig2=sig.Clone()
   h1.Divide(hwoE)
   h3.Divide(hwoE)
   #sig2.Scale(1.0/sf)
   if args.year=="2018": sig2.Add(hwoE)
   if args.year=="2018": sig2.Divide(hwoE)
   h1.GetXaxis().SetTitle(title[i])
   h1.GetXaxis().SetLabelSize(0.08)
   h1.GetYaxis().SetLabelSize(0.08)
   h1.GetYaxis().SetTitle("Obs./Exp.")
   h1.GetXaxis().SetNdivisions(505)
   h1.GetYaxis().SetNdivisions(5)

   h1.GetXaxis().SetTitleSize(0.15)
   h1.GetYaxis().SetTitleSize(0.15)
   h1.GetYaxis().SetTitleOffset(0.56)
   h1.GetXaxis().SetTitleOffset(1.04)
   h1.GetXaxis().SetLabelSize(0.11)
   h1.GetYaxis().SetLabelSize(0.11)
   h1.GetXaxis().SetTitleFont(42)
   h1.GetYaxis().SetTitleFont(42)

   h1.Draw("e0p")
   h3.Draw("e2same")
   #sig2.Draw("histsame")

   c.cd()
   pad1.Draw()

   ROOT.gPad.RedrawAxis()

   c.Modified()
   c.SaveAs("plots/plots_feasibility_3mu_"+args.year+"/"+name[i]+".pdf")
   c.SaveAs("plots/plots_feasibility_3mu_"+args.year+"/"+name[i]+".png")

