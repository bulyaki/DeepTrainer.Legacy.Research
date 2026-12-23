//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System;
using System.Threading;
using Microsoft.Owin.Hosting;

namespace DeepTrainerTesterService
{
    class Program
    {
        static readonly string baseAddress = Environment.GetEnvironmentVariable("DEEPTRAINER_URL") ?? "http://127.0.0.1:8080/";
        static void Main(string[] args)
        {
            using (WebApp.Start<Startup>(url: baseAddress))
            {
                Thread.Sleep(Timeout.Infinite);
            }
        }
    }
}
