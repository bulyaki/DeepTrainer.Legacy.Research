//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System.Collections.Generic;
using System.Net;
using System.Net.Http;
using System.Web.Http;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService.Controllers
{
    public class NeuralNetworkController : ApiController
    {
        [Route("learn/{iterations}")]
        [HttpGet]
        public IEnumerable<double> Learn(int iterations)
        {
            for(int i = 0; i < iterations; ++i)
            {
                yield return NeuralNetworkManager.Instance.Learn().Result;
            }
        }

        protected override void Dispose(bool disposing)
        {
            base.Dispose(disposing);
        }
    }
}
