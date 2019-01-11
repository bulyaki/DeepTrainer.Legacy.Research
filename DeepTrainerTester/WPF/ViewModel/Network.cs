using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using NetworkViewer.NetworkViewUtils;
using NetworkViewer.NetworkModel;
using System.Windows;
using System.Diagnostics;
using NetworkViewer;
using DeepTrainerTester.Model;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Threading;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Common;
using System.Threading.Tasks;

namespace DeepTrainerTester.ViewModel
{
    public partial class NeuralNetworkGraph : DataVisualizationViewModelBase, IDataConsumer
    {
        #region Internal Data Members
        private readonly SynchronizationContext synchronizationContext;

        /// <summary>
        /// This is the network that is displayed in the window.
        /// It is the main part of the view-model.
        /// </summary>
        public NetworkViewModel network = null;

        ///
        /// The current scale at which the content is being viewed.
        /// 
        private double contentScale = 1;

        ///
        /// The X coordinate of the offset of the viewport onto the content (in content coordinates).
        /// 
        private double contentOffsetX = 0;

        ///
        /// The Y coordinate of the offset of the viewport onto the content (in content coordinates).
        /// 
        private double contentOffsetY = 0;

        ///
        /// The width of the content (in content coordinates).
        /// 
        private double contentWidth = 10000;

        ///
        /// The heigth of the content (in content coordinates).
        /// 
        private double contentHeight = 10000;

        ///
        /// The width of the viewport onto the content (in content coordinates).
        /// The value for this is actually computed by the main window's ZoomAndPanControl and update in the
        /// view-model so that the value can be shared with the overview window.
        /// 
        private double contentViewportWidth = 0;

        ///
        /// The height of the viewport onto the content (in content coordinates).
        /// The value for this is actually computed by the main window's ZoomAndPanControl and update in the
        /// view-model so that the value can be shared with the overview window.
        /// 
        private double contentViewportHeight = 0;

        #endregion Internal Data Members

        #region IDataConsumer implementation

        public EDataType DataType { get; } = EDataType.NetworkGraphView;
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();

        #endregion

        private NeuralNetworkModel NetworkModel { get; set; }
        public NeuralNetworkGraph(IDataProvider dataProvider, NeuralNetworkModel model)
        {
            this.DataProvider = dataProvider;
            synchronizationContext = SynchronizationContext.Current;
            NetworkModel = model;
            NetworkModel.NeuralNetworkModelPropertyChanged += NetworkModel_NeuralNetworkModelPropertyChanged;
            PopulateWithNetworkData();
        }
        
        private async void NetworkModel_NeuralNetworkModelPropertyChanged(object sender, System.ComponentModel.PropertyChangedEventArgs e)
        {
            await PopulateWithNetworkData();
        }

        /// <summary>
        /// This is the network that is displayed in the window.
        /// It is the main part of the view-model.
        /// </summary>
        public NetworkViewModel Network
        {
            get
            {
                return network;
            }
            set
            {
                network = value;

                OnPropertyChanged("Network");
            }
        }

        ///
        /// The current scale at which the content is being viewed.
        /// 
        public double ContentScale
        {
            get
            {
                return contentScale;
            }
            set
            {
                contentScale = value;

                OnPropertyChanged("ContentScale");
            }
        }

        ///
        /// The X coordinate of the offset of the viewport onto the content (in content coordinates).
        /// 
        public double ContentOffsetX
        {
            get
            {
                return contentOffsetX;
            }
            set
            {
                contentOffsetX = value;

                OnPropertyChanged("ContentOffsetX");
            }
        }

        ///
        /// The Y coordinate of the offset of the viewport onto the content (in content coordinates).
        /// 
        public double ContentOffsetY
        {
            get
            {
                return contentOffsetY;
            }
            set
            {
                contentOffsetY = value;

                OnPropertyChanged("ContentOffsetY");
            }
        }

        ///
        /// The width of the content (in content coordinates).
        /// 
        public double ContentWidth
        {
            get
            {
                return contentWidth;
            }
            set
            {
                contentWidth = value;

                OnPropertyChanged("ContentWidth");
            }
        }

        ///
        /// The heigth of the content (in content coordinates).
        /// 
        public double ContentHeight
        {
            get
            {
                return contentHeight;
            }
            set
            {
                contentHeight = value;

                OnPropertyChanged("ContentHeight");
            }
        }

        ///
        /// The width of the viewport onto the content (in content coordinates).
        /// The value for this is actually computed by the main window's ZoomAndPanControl and update in the
        /// view-model so that the value can be shared with the overview window.
        /// 
        public double ContentViewportWidth
        {
            get
            {
                return contentViewportWidth;
            }
            set
            {
                contentViewportWidth = value;

                OnPropertyChanged("ContentViewportWidth");
            }
        }

        ///
        /// The heigth of the viewport onto the content (in content coordinates).
        /// The value for this is actually computed by the main window's ZoomAndPanControl and update in the
        /// view-model so that the value can be shared with the overview window.
        /// 
        public double ContentViewportHeight
        {
            get
            {
                return contentViewportHeight;
            }
            set
            {
                contentViewportHeight = value;

                OnPropertyChanged("ContentViewportHeight");
            }
        }

        /// <summary>
        /// Called when the user has started to drag out a connector, thus creating a new connection.
        /// </summary>
        public ConnectionViewModel ConnectionDragStarted(ConnectorViewModel draggedOutConnector, Point curDragPoint)
        {
            //
            // Create a new connection to add to the view-model.
            //
            var connection = new ConnectionViewModel();

            if (draggedOutConnector.Type == ConnectorType.Output)
            {
                //
                // The user is dragging out a source connector (an output) and will connect it to a destination connector (an input).
                //
                connection.SourceConnector = draggedOutConnector;
                connection.DestConnectorHotspot = curDragPoint;
            }
            else
            {
                //
                // The user is dragging out a destination connector (an input) and will connect it to a source connector (an output).
                //
                connection.DestConnector = draggedOutConnector;
                connection.SourceConnectorHotspot = curDragPoint;
            }

            //
            // Add the new connection to the view-model.
            //
            this.Network.Connections.Add(connection);

            return connection;
        }

        /// <summary>
        /// Called to query the application for feedback while the user is dragging the connection.
        /// </summary>
        public void QueryConnnectionFeedback(ConnectorViewModel draggedOutConnector, ConnectorViewModel draggedOverConnector, out object feedbackIndicator, out bool connectionOk)
        {
            if (draggedOutConnector == draggedOverConnector)
            {
                //
                // Can't connect to self!
                // Provide feedback to indicate that this connection is not valid!
                //
                feedbackIndicator = new ConnectionBadIndicator();
                connectionOk = false;
            }
            else
            {
                var sourceConnector = draggedOutConnector;
                var destConnector = draggedOverConnector;

                //
                // Only allow connections from output connector to input connector (ie each
                // connector must have a different type).
                // Also only allocation from one node to another, never one node back to the same node.
                //
                connectionOk = sourceConnector.ParentNode != destConnector.ParentNode &&
                                 sourceConnector.Type != destConnector.Type;

                if (connectionOk)
                {
                    // 
                    // Yay, this is a valid connection!
                    // Provide feedback to indicate that this connection is ok!
                    //
                    feedbackIndicator = new ConnectionOkIndicator();
                }
                else
                {
                    //
                    // Connectors with the same connector type (eg input & input, or output & output)
                    // can't be connected.
                    // Only connectors with separate connector type (eg input & output).
                    // Provide feedback to indicate that this connection is not valid!
                    //
                    feedbackIndicator = new ConnectionBadIndicator();
                }
            }
        }

        /// <summary>
        /// Called as the user continues to drag the connection.
        /// </summary>
        public void ConnectionDragging(Point curDragPoint, ConnectionViewModel connection)
        {
            if (connection.DestConnector == null)
            {
                connection.DestConnectorHotspot = curDragPoint;
            }
            else
            {
                connection.SourceConnectorHotspot = curDragPoint;
            }
        }

        /// <summary>
        /// Called when the user has finished dragging out the new connection.
        /// </summary>
        public void ConnectionDragCompleted(ConnectionViewModel newConnection, ConnectorViewModel connectorDraggedOut, ConnectorViewModel connectorDraggedOver)
        {
            if (connectorDraggedOver == null)
            {
                //
                // The connection was unsuccessful.
                // Maybe the user dragged it out and dropped it in empty space.
                //
                this.Network.Connections.Remove(newConnection);
                return;
            }

            //
            // Only allow connections from output connector to input connector (ie each
            // connector must have a different type).
            // Also only allocation from one node to another, never one node back to the same node.
            //
            bool connectionOk = connectorDraggedOut.ParentNode != connectorDraggedOver.ParentNode &&
                                connectorDraggedOut.Type != connectorDraggedOver.Type;

            if (!connectionOk)
            {
                //
                // Connections between connectors that have the same type,
                // eg input -> input or output -> output, are not allowed,
                // Remove the connection.
                //
                this.Network.Connections.Remove(newConnection);
                return;
            }

            //
            // The user has dragged the connection on top of another valid connector.
            //

            //
            // Remove any existing connection between the same two connectors.
            //
            var existingConnection = FindConnection(connectorDraggedOut, connectorDraggedOver);
            if (existingConnection != null)
            {
                this.Network.Connections.Remove(existingConnection);
            }

            //
            // Finalize the connection by attaching it to the connector
            // that the user dragged the mouse over.
            //
            if (newConnection.DestConnector == null)
            {
                newConnection.DestConnector = connectorDraggedOver;
            }
            else
            {
                newConnection.SourceConnector = connectorDraggedOver;
            }
        }

        /// <summary>
        /// Retrieve a connection between the two connectors.
        /// Returns null if there is no connection between the connectors.
        /// </summary>
        public ConnectionViewModel FindConnection(ConnectorViewModel connector1, ConnectorViewModel connector2)
        {
            Trace.Assert(connector1.Type != connector2.Type);

            //
            // Figure out which one is the source connector and which one is the
            // destination connector based on their connector types.
            //
            var sourceConnector = connector1.Type == ConnectorType.Output ? connector1 : connector2;
            var destConnector = connector1.Type == ConnectorType.Output ? connector2 : connector1;

            //
            // Now we can just iterate attached connections of the source
            // and see if it each one is attached to the destination connector.
            //

            foreach (var connection in sourceConnector.AttachedConnections)
            {
                if (connection.DestConnector == destConnector)
                {
                    //
                    // Found a connection that is outgoing from the source connector
                    // and incoming to the destination connector.
                    //
                    return connection;
                }
            }

            return null;
        }

        /// <summary>
        /// Delete the currently selected nodes from the view-model.
        /// </summary>
        public void DeleteSelectedNodes()
        {
            // Take a copy of the selected nodes list so we can delete nodes while iterating.
            var nodesCopy = this.Network.Nodes.ToArray();
            foreach (var node in nodesCopy)
            {
                if (node.IsSelected)
                {
                    DeleteNode(node);
                }
            }
        }

        /// <summary>
        /// Delete the node from the view-model.
        /// Also deletes any connections to or from the node.
        /// </summary>
        public void DeleteNode(NodeViewModel node)
        {
            //
            // Remove all connections attached to the node.
            //
            this.Network.Connections.RemoveRange(node.AttachedConnections);

            //
            // Remove the node from the network.
            //
            this.Network.Nodes.Remove(node);
        }

        /// <summary>
        /// Create a node and add it to the view-model.
        /// </summary>
        public async Task<NodeViewModel> CreateNode(string name, Point nodeLocation, bool centerNode)
        {
            var node = await Task.Run(() =>
            {
                var innerNode = new NodeViewModel(name);
                innerNode.X = nodeLocation.X;
                innerNode.Y = nodeLocation.Y;

                innerNode.InputConnectors.Add(new ConnectorViewModel("In"));
                innerNode.OutputConnectors.Add(new ConnectorViewModel("Out"));

                if (centerNode)
                {
                    // 
                    // We want to center the node.
                    //
                    // For this to happen we need to wait until the UI has determined the 
                    // size based on the node's data-template.
                    //
                    // So we define an anonymous method to handle the SizeChanged event for a node.
                    //
                    // Note: If you don't declare sizeChangedEventHandler before initializing it you will get
                    //       an error when you try and unsubscribe the event from within the event handler.
                    //
                    EventHandler<EventArgs> sizeChangedEventHandler = null;
                    sizeChangedEventHandler = delegate (object sender, EventArgs e)
                    {
                        //
                        // This event handler will be called after the size of the node has been determined.
                        // So we can now use the size of the node to modify its position.
                        //
                        innerNode.X -= innerNode.Size.Width / 2;
                        innerNode.Y -= innerNode.Size.Height / 2;

                        //
                        // Don't forget to unhook the event, after the initial centering of the node
                        // we don't need to be notified again of any size changes.
                        //
                        innerNode.SizeChanged -= sizeChangedEventHandler;
                    };

                    //
                    // Now we hook the SizeChanged event so the anonymous method is called later
                    // when the size of the node has actually been determined.
                    //
                    innerNode.SizeChanged += sizeChangedEventHandler;
                }

                return innerNode;
            });
            //
            // Add the node to the view-model.
            //
            this.Network.Nodes.Add(node);

            return node;
        }

        /// <summary>
        /// Utility method to delete a connection from the view-model.
        /// </summary>
        public void DeleteConnection(ConnectionViewModel connection)
        {
            this.Network.Connections.Remove(connection);
            }


        #region Private Methods

        private async Task PopulateWithNetworkData()
        {
            if (Monitor.TryEnter(DataProvider?.SharedProviderMutex))
            {
                try
                {
                        await App.Current.Dispatcher.BeginInvoke((Action)async delegate () 
                        {
                            if (this.Network == null || this.Network.Nodes.Count == 0)
                            {
                                this.Network = new NetworkViewModel();
                            }
                            //
                            // Create some nodes and add them to the view-model.
                            //
                            List<uint> neuronCounts;
                            if (this.NetworkModel == null || this.NetworkModel.NeuronCounts == null)
                            {
                                return;
                            }
                            else
                            {
                                neuronCounts = this.NetworkModel.NeuronCounts;
                                foreach (var i in neuronCounts)
                                {
                                    if (i > 512 || i == 0)
                                        return;
                                }
                            }

                            this.Network.Connections.Clear();
                            this.Network.Nodes.Clear();
                            
                            for (int layer = 0; layer < neuronCounts.Count - 1; layer++)
                            {
                                List<NodeViewModel> prevNodes = new List<NodeViewModel>();
                                List<NodeViewModel> nodes = new List<NodeViewModel>();
                                for (int prevNeuron = 0; prevNeuron < neuronCounts[layer]; prevNeuron++)
                                {
                                    NodeViewModel node = await this.CreateNode("Node", new Point(50 + layer * 250, 20 + prevNeuron * 100), false);
                                    node.X = 50 + layer * 250;
                                    node.Y = 20 + prevNeuron * 100;
                                    prevNodes.Add(node);
                                }

                                for (int neuron = 0; neuron < neuronCounts[layer + 1]; neuron++)
                                {
                                    NodeViewModel node = await this.CreateNode("Node", new Point(50 + (layer + 1) * 250, 20 + neuron * 100), false);
                                    nodes.Add(node);
                                }
                                List<ConnectionViewModel> connections = new List<ConnectionViewModel>();
                                for (int prevNeuron = 0; prevNeuron < neuronCounts[layer]; prevNeuron++)
                                {
                                    for (int neuron = 0; neuron < neuronCounts[layer + 1]; neuron++)
                                    {
                                        ConnectionViewModel connection = new ConnectionViewModel();
                                        connection.SourceConnector = prevNodes[prevNeuron].OutputConnectors[0];
                                        connection.DestConnector = nodes[neuron].InputConnectors[0];
                                        connections.Add(connection);
                                    }
                                }

                                this.Network.Connections.AddRange(connections);
                            }
                        });
                }
                finally
                {
                    Monitor.Exit(DataProvider?.SharedProviderMutex);
                }
            }
        }

        #endregion Private Methods

        /// <summary>
        /// Event raised when the ZoomAndPanControl is loaded.
        /// </summary>
        private void overview_Loaded(object sender, RoutedEventArgs e)
        {
            //
            // Update the scale so that the entire content fits in the window.
            //
            //overview.ScaleToFit();
        }

        /// <summary>
        /// Event raised when the size of the ZoomAndPanControl changes.
        /// </summary>
        private void overview_SizeChanged(object sender, SizeChangedEventArgs e)
        {
            //
            // Update the scale so that the entire content fits in the window.
            //
            //overview.ScaleToFit();
        }

        /// <summary>
        /// Event raised when the user drags the overview zoom rect.
        /// </summary>
        private void overviewZoomRectThumb_DragDelta(object sender, DragDeltaEventArgs e)
        {
            //
            // Update the position of the overview rect as the user drags it around.
            //
            //double newContentOffsetX = Math.Min(Math.Max(0.0, Canvas.GetLeft(overviewZoomRectThumb) + e.HorizontalChange), this.ViewModel.ContentWidth - this.ViewModel.ContentViewportWidth);
            //Canvas.SetLeft(overviewZoomRectThumb, newContentOffsetX);
            //
            //double newContentOffsetY = Math.Min(Math.Max(0.0, Canvas.GetTop(overviewZoomRectThumb) + e.VerticalChange), this.ViewModel.ContentHeight - this.ViewModel.ContentViewportHeight);
            //Canvas.SetTop(overviewZoomRectThumb, newContentOffsetY);
        }

        /// <summary>
        /// Event raised on mouse down.
        /// </summary>
        private void Window_MouseDown(object sender, MouseButtonEventArgs e)
        {
            //
            // Update the position of the overview rect to the point that was clicked.
            //
            //Point clickedPoint = e.GetPosition(networkControl);
            //double newX = clickedPoint.X - (overviewZoomRectThumb.Width / 2);
            //double newY = clickedPoint.Y - (overviewZoomRectThumb.Height / 2);
            //Canvas.SetLeft(overviewZoomRectThumb, newX);
            //Canvas.SetTop(overviewZoomRectThumb, newY);
        }


    }
}
