//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTesterService.Model;
using System.Web.Http;

namespace DeepTrainerTesterService.Controllers
{
    [Authorize]
    [RoutePrefix("api/NeuralNetwork")]
    public class NeuralNetworkController : ApiController
    {
        [Route("learn/{iterations}")]
        [HttpGet]
        public IHttpActionResult Learn(int iterations)
        {
            if (iterations < 1 || iterations > 1000) return BadRequest("Choose 1 to 1000 iterations.");
            var session = NeuralNetworkManager.ForUser(User);
            if (session.CurrentModel == null) return BadRequest("Set up a network first.");
            return Ok(session.Learn(iterations));
        }

        [Route("state")]
        [HttpGet]
        public IHttpActionResult State()
        {
            var session = NeuralNetworkManager.ForUser(User);
            if (session.CurrentModel == null) return BadRequest("Set up a network first.");
            return Ok(session.ExportState());
        }

        [Route("state")]
        [HttpPost]
        public IHttpActionResult State(NeuralNetworkStateModel stateModel)
        {
            if (!ModelState.IsValid) return BadRequest(ModelState);
            var session = NeuralNetworkManager.ForUser(User);
            if (session.CurrentModel == null) return BadRequest("Set up the dataset first.");
            try { session.ImportState(stateModel); }
            catch (System.ArgumentException ex) { return BadRequest(ex.Message); }
            return Ok();
        }
    }
}
