//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterService.Model;
using System.Collections.Generic;
using System.Web.Http;

namespace DeepTrainerTesterService.Controllers
{
    [RoutePrefix("api/NeuralNetwork")]
    public class NeuralNetworkController : ApiController
    {
        [Authorize]
        [Route("learn/{iterations}")]
        [HttpGet]
        public IEnumerable<double> Learn(int iterations)
        {
            for(int i = 0; i < iterations; ++i)
            {
                yield return NeuralNetworkManager.Instance.Learn().Result;
            }
        }

        [Authorize]
        [Route("state")]
        [HttpGet]
        public IHttpActionResult State()
        {
            if (NeuralNetworkManager.Instance.CurrentModel == null)
            {
                return BadRequest();
            }
            return Ok(NeuralNetworkManager.Instance.ExportState().Result);
        }

        [Authorize]
        [Route("state")]
        [HttpPost]
        public IHttpActionResult State(NeuralNetworkStateModel stateModel)
        {
            NeuralNetworkManager.Instance.ImportState(stateModel);
            return Ok();
        }

        protected override void Dispose(bool disposing)
        {
            base.Dispose(disposing);
        }
    }
}
