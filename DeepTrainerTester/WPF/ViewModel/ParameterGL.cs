//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Drawing;
using DeepTrainer.Managed;
using DeepTrainerTester.Common;
using DeepTrainerTester.Interfaces;
using DeepTrainerTester.Model;
using OxyPlot;
using OxyPlot.Series;
using SharpGL;
using System.Windows.Input;
using System.Windows;
using SharpGL.WPF;
using SystemColors = System.Windows.SystemColors;

namespace DeepTrainerTester.ViewModel
{
    public partial class ParameterGL : DataVisualizationViewModelBase, IDataConsumer
    {
        #region OpenGL related variables
        OpenGL gl;
        bool HQBlending = true;
        float MMin, MMax;
        float MaxX, MaxY, MaxZ;
        Matrix matrix;
        int MouseX;
        int MouseY;
        int FoV;
        float AspectRatio;
        uint StartOfDisplayList;
        float nRange, xRange, yRange;
        float Near, Far, Trans;
        float CameraRotationX, CameraRotationY, CameraRotationZ;
        float x, y, xstep, ystep, w, h;

        #endregion

        #region Data shared from learn thread
        private NeuralNetworkModel Model = null;
        private Matrix currentMatrix = null;
        #endregion //Data shared from learn thread

        #region IDataConsumer implementation

        private EDataType dataType = EDataType.LayerParameterMatrix;


        private RelayCommand _mouseMoveCommand;
        public RelayCommand MouseMoveCommand
        {
            get
            {
                if (_mouseMoveCommand == null) return _mouseMoveCommand = new RelayCommand(param => ExecuteMouseMove((MouseEventArgs)param));
                return _mouseMoveCommand;
            }
            set { _mouseMoveCommand = value; }
        }

        private void ExecuteMouseMove(MouseEventArgs e)
        {
            if (e.LeftButton == MouseButtonState.Pressed)
            {
                CameraRotationY += (float)(e.GetPosition((IInputElement)e.Source).X - MouseX) / 4.0f;
                MouseX = (int)e.GetPosition((IInputElement)e.Source).X;
                CameraRotationX += (float)(e.GetPosition((IInputElement)e.Source).Y - MouseY) / 4.0f;
                MouseY = (int)e.GetPosition((IInputElement)e.Source).Y;
            }
        }

        /*
        private void openGLControl_MouseMove(object sender, MouseEventArgs e)
        {
            if (e.Button == MouseButtons.Left)
            {
                CameraRotationY += (float)(e.Location.X - MouseX) / 4.0f;
                MouseX = e.Location.X;
                CameraRotationX += (float)(e.Location.Y - MouseY) / 4.0f;
                MouseY = e.Location.Y;
            }
        }

        private void numericUpDown1_ValueChanged(object sender, EventArgs e)
        {
            var maxOutputs = neuralNetwork.Layers - 1;
            if (layersUpDown.Value >= maxOutputs) layersUpDown.Value = maxOutputs - 1;
            if (layersUpDown.Value < 0) layersUpDown.Value = 0;
            DataProvider?.ResetData();
        }

        private void openGLControl_MouseDown(object sender, MouseEventArgs e)
        {
            MouseX = e.Location.X;
            MouseY = e.Location.Y;
        }
        */
        public EDataType DataType { get { return dataType; } }
        public IDataProvider DataProvider { get; set; }
        public object SharedConsumerMutex { get; set; } = new object();

        #endregion

        private uint selectedOutput = 1;
        public uint SelectedOutput { get { return selectedOutput; } set { selectedOutput = value; DataProvider?.ResetData(); OnPropertyChanged(); } }

        private uint comboSelectedIndex = 0;
        public uint ComboSelectedIndex { get { return comboSelectedIndex; } set { comboSelectedIndex = value; DataProvider?.ResetData(); OnPropertyChanged(); } }
        
        private uint outputCount = 0;
        public uint OutputCount { get { return outputCount; } set { outputCount = value; OnPropertyChanged(); } }

        private NeuralNetworkModel neuralNetworkModel;
        public NeuralNetworkModel NeuralNetworkModel { get { return neuralNetworkModel; } set { neuralNetworkModel = value; OnPropertyChanged(); } }

        public int HashCode { get { return (int)((object)this).GetHashCode(); } }
        private OpenGLControl openGLControl;


        public ParameterGL(IDataProvider dataProvider, OpenGLControl glControl, NeuralNetworkModel model) : base()
        {
            openGLControl = glControl;
            Model = model;
            Near = 0.1f;
            Far = 10;
            Trans = -2.3f;
            FoV = 90;
            CameraRotationX = 0.0f;
            CameraRotationY = 0.0f;
            CameraRotationZ = 0.0f;
            HQBlending = true;
            this.DataProvider = dataProvider;
            DataProvider?.ResetData();

            //layersUpDown.Maximum = Model.NeuralNetworkParameters.GetLayerCount() - 1;
            //Title = "Layer Parameter Matrix Visualization";
            InitializeGL();
        }

        public void InitializeGL()
        {
            if (this.openGLControl != null)
            {
                gl = this.openGLControl.OpenGL;

                gl.MatrixMode(OpenGL.GL_PROJECTION);
                gl.LoadIdentity();
                AspectRatio = (float)this.openGLControl.ActualWidth / (float)this.openGLControl.ActualHeight;
                gl.Perspective(FoV, AspectRatio, Near, Far);
                gl.Viewport(0, 0, (int)this.openGLControl.ActualWidth, (int)this.openGLControl.ActualHeight);
                gl.MatrixMode(OpenGL.GL_MODELVIEW);
                gl.LoadIdentity();
                gl.BlendFunc(OpenGL.GL_SRC_ALPHA, OpenGL.GL_ONE_MINUS_SRC_ALPHA);
                gl.Hint(OpenGL.GL_LINE_SMOOTH_HINT, OpenGL.GL_NICEST);
                gl.Hint(OpenGL.GL_POLYGON_SMOOTH_HINT, OpenGL.GL_NICEST);
                gl.LineWidth(0.5f);
                gl.ShadeModel(OpenGL.GL_SMOOTH);
                gl.ClearColor((float)SystemColors.ControlColor.R / 255.0f, (float)SystemColors.ControlColor.G / 255.0f, (float)SystemColors.ControlColor.B / 255.0f, 1.0f);
            }
        }

        public void ResizeGL()
        {
            DestroyScene();

            InitializeGL();
            this.openGLControl.InvalidateVisual();
            CreateScene();
            gl.ClearColor((float)SystemColors.ControlColor.R / 255.0f, (float)SystemColors.ControlColor.G / 255.0f, (float)SystemColors.ControlColor.B / 255.0f, 1.0f);
            DrawObjects();
        }

        public override void PeriodicUpdate(object sender, EventArgs e)
        {
            if (Monitor.TryEnter(DataProvider.SharedProviderMutex, 100))
            {
                try
                {
                    updateTimer.IsEnabled = false;

                    var data = DataProvider?.GetData(dataType);
                    if (data != null)
                    {
                        var neuralNetwork = data as NeuralNetwork;
                        if (neuralNetwork != null)
                        {
                            OutputCount = neuralNetwork.Layers - 1;
                            //this.layersUpDown.Maximum = neuralNetwork.Layers - 1;

                            switch (comboSelectedIndex)
                            {
                                case 0: this.matrix = neuralNetwork.GetWeight((uint)SelectedOutput); break;
                                case 1: this.matrix = neuralNetwork.GetWeightUpdate((uint)SelectedOutput); break;
                                case 2: this.matrix = neuralNetwork.GetWeightGradient((uint)SelectedOutput); break;
                                case 3: this.matrix = neuralNetwork.GetMetaWeightGradient((uint)SelectedOutput); break;
                            }

                            //this.matrix = neuralNetwork.GetMetaWeightGradient((uint)2);
                            DestroyScene();
                            CreateScene();
                            //UpdateWindow();
                        }
                    }
                }
                finally
                {
                    updateTimer.IsEnabled = true;
                    Monitor.Exit(DataProvider.SharedProviderMutex);
                }
            }
        }

        public override void UpdateWindow()
        {
            if (Monitor.TryEnter(DataProvider.SharedProviderMutex, 100))
            {
                try
                {
                    gl.PushMatrix();
                    gl.Clear(OpenGL.GL_COLOR_BUFFER_BIT | OpenGL.GL_DEPTH_BUFFER_BIT);
                    RenderGL();
                    gl.PopMatrix();
                }
                finally
                {
                    Monitor.Exit(DataProvider.SharedProviderMutex);
                }
            }
        }

        /*
        private void openGLControl_OpenGLDraw(object sender, SharpGL.RenderEventArgs args)
        {
            if (Monitor.TryEnter(DataProvider.SharedProviderMutex, 100))
            {
                try
                {
                    gl.PushMatrix();
                    gl.Clear(OpenGL.GL_COLOR_BUFFER_BIT | OpenGL.GL_DEPTH_BUFFER_BIT);
                    RenderGL();
                    gl.PopMatrix();
                }
                finally
                {
                    Monitor.Exit(DataProvider.SharedProviderMutex);
                }
            }
        }
        */

        //---------------------------------------------------------------------------
        void CreateScene()
        {
            StartOfDisplayList = gl.GenLists(1);

            gl.NewList(StartOfDisplayList, OpenGL.GL_COMPILE);
            DrawCoords();
            DrawGraph();
            gl.EndList();
        }

        //---------------------------------------------------------------------------
        void DestroyScene()
        {
            gl.DeleteLists(StartOfDisplayList, 1);
            gl.Flush();
        }

        void RenderGL()
        {
            try
            {
                gl.LineWidth(0.5f);
                gl.MatrixMode(OpenGL.GL_PROJECTION);
                gl.LoadIdentity();
                AspectRatio = (float)this.openGLControl.ActualWidth / (float)this.openGLControl.ActualHeight;

                gl.Perspective(FoV, AspectRatio, Near, Far);
                gl.Viewport(0, 0, (int)this.openGLControl.ActualWidth, (int)this.openGLControl.ActualHeight);
                gl.Translate(0.0f, 0.0f, Trans);

                gl.Rotate(CameraRotationX, 1.0, 0.0, 0.0);
                gl.Rotate(CameraRotationY, 0.0, 1.0, 0.0);
                gl.Rotate(CameraRotationZ, 0.0, 0.0, 1.0);
                gl.MatrixMode(OpenGL.GL_MODELVIEW);
                gl.LoadIdentity();

                DrawObjects();
            }
            catch (Exception ex)
            {
                throw;
            }
        }

        void DrawObjects()
        {
            try
            {
                gl.LoadIdentity();
                //                gl.PushMatrix();
                gl.CallList(StartOfDisplayList);
                gl.CallList(StartOfDisplayList + 1);

                //                gl.PopMatrix();
                //                gl.Flush();
            }
            catch (Exception ex)
            {
                throw;
            }
        }

        //---------------------------------------------------------------------------
        void DrawCoords()
        {
            try
            {
                //    Coords = gluNewQuadric();
                //    gluQuadricDrawStyle(Coords, GLU_FILL);
                //    gluQuadricNormals(Coords, GLU_SMOOTH);

                gl.LineWidth(0.2f);
                gl.Enable(OpenGL.GL_BLEND);
                gl.Enable(OpenGL.GL_POLYGON_SMOOTH);
                gl.Enable(OpenGL.GL_LINE_SMOOTH);
                //      glEnable(GL_DEPTH_TEST);
                gl.Color(0.5f, 0.5f, 1.0f);

                gl.Begin(OpenGL.GL_LINE_LOOP);
                gl.Vertex(1.0f, 1.0f, 1.0f);
                gl.Vertex(1.0f, -1.0f, 1.0f);
                gl.Vertex(-1.0f, -1.0f, 1.0f);
                gl.Vertex(-1.0f, 1.0f, 1.0f);
                gl.End();
                gl.Begin(OpenGL.GL_LINE_LOOP);
                gl.Vertex(1.0, 1.0, -1.0);
                gl.Vertex(1.0, -1.0, -1.0);
                gl.Vertex(-1.0, -1.0, -1.0);
                gl.Vertex(-1.0, 1.0, -1.0);
                gl.End();

                gl.Begin(OpenGL.GL_LINES);
                gl.Vertex(1.0f, 1.0f, 1.0f);
                gl.Vertex(1.0f, 1.0f, -1.0f);
                gl.Vertex(-1.0f, 1.0f, 1.0f);
                gl.Vertex(-1.0f, 1.0f, -1.0f);
                gl.Vertex(1.0f, -1.0f, 1.0f);
                gl.Vertex(1.0f, -1.0f, -1.0f);
                gl.Vertex(-1.0f, -1.0f, 1.0f);
                gl.Vertex(-1.0f, -1.0f, -1.0f);
                gl.End();

                double yy = (0.0 - MMin) / ((MMax - MMin) / 2.0) - 1.0;

                gl.Color(0.5f, 0.5f, 1.0f, 1.0f);
                gl.LineWidth(0.5f);

                gl.Begin(OpenGL.GL_LINES);
                gl.Vertex(-1.0f, yy, -1.2f);
                gl.Vertex(-1.0f, yy, 1.2f);
                gl.Vertex(-1.0f, yy, -1.2f);
                gl.Vertex(-1.1f, yy, -1.0f);
                gl.Vertex(-1.0f, yy, -1.2f);
                gl.Vertex(-0.9f, yy, -1.0f);

                gl.Vertex(-1.0f, -1.2f, 1.0f);
                gl.Vertex(-1.0f, 1.2f, 1.0f);
                gl.Vertex(-1.0f, 1.2f, 1.0f);
                gl.Vertex(-1.1f, 1.0f, 1.0f);
                gl.Vertex(-1.0f, 1.2f, 1.0f);
                gl.Vertex(-0.9f, 1.0f, 1.0f);

                gl.Vertex(-1.2f, yy, 1.0f);
                gl.Vertex(1.2f, yy, 1.0f);
                gl.Vertex(1.2f, yy, 1.0f);
                gl.Vertex(1.0f, yy, 1.1f);
                gl.Vertex(1.2f, yy, 1.0f);
                gl.Vertex(1.0f, yy, 0.9f);
                gl.End();


                float scale = 0.2f;
                gl.Color(0.0f, 0.0f, 0.0f, 0.5f);

                gl.PushMatrix();
                gl.Translate(1.0, 1.0, -0.9);
                gl.Scale(scale, scale, scale);
                //gl.DrawText3D("Arial", 10, 2, 0.1f, MMax.ToString());
                gl.PopMatrix();

                gl.PushMatrix();
                gl.Translate(1.0, -1.3, -0.9);
                gl.Scale(scale, scale, scale);
                //gl.DrawText3D("Arial", 10, 2, 0.1f, MMin.ToString());
                gl.PopMatrix();

                gl.PushMatrix();
                gl.Rotate(-90f, 1.0f, 0.0f, 0.0f);
                gl.Translate(yy, 1.1f, -1.0f);
                gl.Scale(scale, scale, scale);
                //gl.DrawText3D("Arial", 10, 2, 0.1f, (MaxZ + 1.0f).ToString());
                gl.PopMatrix();

                gl.PushMatrix();
                gl.Rotate(-90f, 0.0f, 0.0f, 1.0f);
                gl.Rotate(-90f, 0.0f, 1.0f, 0.0f);
                gl.Translate(yy, 1.1f, 0.7f);
                gl.Scale(scale, scale, scale);
                //gl.DrawText3D("Arial", 10, 2, 0.1f, (MaxX + 1.0f).ToString());
                gl.PopMatrix();


            }
            catch (Exception ex)
            {
                throw;
            }
        }

        //---------------------------------------------------------------------------
        void DrawGraph()
        {
            if (matrix == null) return;
            try
            {
                Matrix localMatrix = new Matrix(matrix);
                {
                    float X1, Y1, Z1;
                    float X2, Y2, Z2;
                    float X3, Y3, Z3;
                    float X4, Y4, Z4;
                    float C1, C2, C3, C4;
                    localMatrix.Normalize(-1.0f, 1.0f, out MMin, out MMax);

                    float Transparency = 0.8f;
                    MaxX = (float)localMatrix.Rows - 1.0f;
                    MaxZ = (float)localMatrix.Columns - 1.0f;

                    gl.Enable(OpenGL.GL_DEPTH_TEST);
                    gl.Enable(OpenGL.GL_BLEND);
                    gl.BlendFunc(OpenGL.GL_ONE, OpenGL.GL_ZERO);
                    if (HQBlending)
                    {
                        gl.Enable(OpenGL.GL_POLYGON_SMOOTH);
                        gl.Enable(OpenGL.GL_LINE_SMOOTH);
                        gl.Hint(OpenGL.GL_PERSPECTIVE_CORRECTION_HINT, OpenGL.GL_FASTEST);
                        gl.Hint(OpenGL.GL_POINT_SMOOTH_HINT, OpenGL.GL_FASTEST);
                        gl.Hint(OpenGL.GL_LINE_SMOOTH_HINT, OpenGL.GL_FASTEST);
                        gl.Hint(OpenGL.GL_POLYGON_SMOOTH_HINT, OpenGL.GL_FASTEST);
                        gl.BlendFunc(OpenGL.GL_ONE, OpenGL.GL_ZERO);
                    }
                    gl.LineWidth(0.5f);
                    gl.Color(0.35f, 0.35f, 1.0f, 1.0f);
                    gl.Begin(OpenGL.GL_LINE_STRIP);
                    gl.Vertex(-1.0f, 1.0f, 1.0f);
                    gl.Vertex(1.0f, 1.0f, 1.0f);
                    gl.Vertex(1.0f, -1.0f, 1.0f);
                    gl.Vertex(-1.0f, -1.0f, 1.0f);
                    gl.End();
                    gl.Begin(OpenGL.GL_LINE_LOOP);
                    gl.Vertex(1.0f, 1.0f, -1.0f);
                    gl.Vertex(1.0f, -1.0f, -1.0f);
                    gl.Vertex(-1.0f, -1.0f, -1.0f);
                    gl.Vertex(-1.0f, 1.0f, -1.0f);
                    gl.End();
                    gl.Begin(OpenGL.GL_LINES);
                    gl.Vertex(1.0f, 1.0f, 1.0f);
                    gl.Vertex(1.0f, 1.0f, -1.0f);
                    gl.Vertex(-1.0f, 1.0f, 1.0f);
                    gl.Vertex(-1.0f, 1.0f, -1.0f);
                    gl.Vertex(1.0f, -1.0f, 1.0f);
                    gl.Vertex(1.0f, -1.0f, -1.0f);
                    gl.Vertex(-1.0f, -1.0f, 1.0f);
                    gl.Vertex(-1.0f, -1.0f, -1.0f);
                    gl.End();

                    gl.Color(0.2f, 0.2f, 0.2f, 1.0f);
                    gl.LineWidth(0.5f);
                    double Multiplier = MMax - MMin;
                    if (Multiplier == 0)
                    {
                        MMax = MMin = 0.000000000001f;
                        Multiplier = 0.000000000001f;
                    }
                    double yy = (0.0 - MMin) / (Multiplier / 2.0) - 1.0;

                    gl.Begin(OpenGL.GL_LINES);
                    gl.Vertex(-1.0f, yy, -1.2f);
                    gl.Vertex(-1.0f, yy, 1.2f);
                    gl.Vertex(-1.0f, yy, -1.2f);
                    gl.Vertex(-1.1f, yy, -1.0f);
                    gl.Vertex(-1.0f, yy, -1.2f);
                    gl.Vertex(-0.9f, yy, -1.0f);

                    gl.Vertex(-1.0f, -1.2f, 1.0f);
                    gl.Vertex(-1.0f, 1.2f, 1.0f);
                    gl.Vertex(-1.0f, 1.2f, 1.0f);
                    gl.Vertex(-1.1f, 1.0f, 1.0f);
                    gl.Vertex(-1.0f, 1.2f, 1.0f);
                    gl.Vertex(-0.9f, 1.0f, 1.0f);

                    gl.Vertex(-1.2f, yy, 1.0f);
                    gl.Vertex(1.2f, yy, 1.0f);
                    gl.Vertex(1.2f, yy, 1.0f);
                    gl.Vertex(1.0f, yy, 1.1f);
                    gl.Vertex(1.2f, yy, 1.0f);
                    gl.Vertex(1.0f, yy, 0.9f);
                    gl.End();

                    if (localMatrix != null)
                    {
                        for (ulong row = 0; row < localMatrix.Rows - 1; row++)
                        {
                            for (ulong column = 0; column < localMatrix.Columns - 1; column++)
                            {

                                X1 = (float)2.0f * ((row - 0.0f) / (float)MaxX) - 1.0f;
                                Y1 = (float)localMatrix[row, column];
                                Z1 = -((float)2.0f * ((column - 0.0f) / (float)MaxZ) - 1.0f);

                                X2 = (float)2.0f * ((row - 0.0f) / (float)MaxX) - 1.0f;
                                Y2 = (float)localMatrix[row, column + 1];
                                Z2 = -((float)2.0f * (((column - 0.0f) + 1.0f) / (float)MaxZ) - 1.0f);

                                X3 = (float)2.0f * (((row - 0.0f) + 1.0f) / (float)MaxX) - 1.0f;
                                Y3 = (float)localMatrix[row + 1, column + 1];
                                Z3 = -((float)2.0f * (((column - 0.0f) + 1.0f) / (float)MaxZ) - 1.0f);

                                X4 = (float)2.0f * (((row - 0.0f) + 1.0f) / (float)MaxX) - 1.0f;
                                Y4 = (float)localMatrix[row + 1, column];
                                Z4 = -((float)2.0f * ((column - 0.0f) / (float)MaxZ) - 1.0f);

                                C1 = (Y1 + 1.0f) / 2.0f;
                                C2 = (Y2 + 1.0f) / 2.0f;
                                C3 = (Y3 + 1.0f) / 2.0f;
                                C4 = (Y4 + 1.0f) / 2.0f;

                                gl.LineWidth(1.0f);
                                gl.Color(0.0f, 0.0f, 0.0f, 0.8f);

                                gl.BlendFunc(OpenGL.GL_SRC_ALPHA, OpenGL.GL_ONE_MINUS_SRC_ALPHA);
                                gl.Begin(OpenGL.GL_LINE_LOOP);
                                gl.Vertex(X1, Y1, Z1);
                                gl.Vertex(X2, Y2, Z2);
                                gl.Vertex(X3, Y3, Z3);
                                gl.Vertex(X4, Y4, Z4);
                                gl.End();
                                if (HQBlending)
                                {
                                    gl.Begin(OpenGL.GL_LINE_LOOP);
                                    gl.Vertex(X4, Y4, Z4);
                                    gl.Vertex(X3, Y3, Z3);
                                    gl.Vertex(X2, Y2, Z2);
                                    gl.Vertex(X1, Y1, Z1);
                                    gl.End();
                                }

                                gl.BlendFunc(OpenGL.GL_SRC_ALPHA, OpenGL.GL_ONE_MINUS_SRC_ALPHA);

                                gl.Begin(OpenGL.GL_QUADS);
                                gl.Color(1.0, C1, 0.0, Transparency);
                                gl.Vertex(X1, Y1, Z1);
                                gl.Color(1.0, C2, 0.0, Transparency);
                                gl.Vertex(X2, Y2, Z2);
                                gl.Color(1.0, C3, 0.0, Transparency);
                                gl.Vertex(X3, Y3, Z3);
                                gl.Color(1.0, C4, 0.0, Transparency);
                                gl.Vertex(X4, Y4, Z4);
                                gl.Color(1.0, C4, 0.0, Transparency);
                                gl.Vertex(X4, Y4, Z4);
                                gl.Color(1.0, C3, 0.0, Transparency);
                                gl.Vertex(X3, Y3, Z3);
                                gl.Color(1.0, C2, 0.0, Transparency);
                                gl.Vertex(X2, Y2, Z2);
                                gl.Color(1.0, C1, 0.0, Transparency);
                                gl.Vertex(X1, Y1, Z1);
                                gl.End();
                            }
                        }
                    }

                    //float scale = 0.2f;
                    //gl.Color(0.0f, 0.0f, 0.0f, 1.0f);
                    //gl.PushMatrix();

                    //TextOutGL->PrintText(AnsiString((double)MMax).SubString(1, 6), 1.0, 1.0, -0.9, scale);
                    //TextOutGL->PrintText(AnsiString((double)MMin).SubString(1, 6), 1.0, -1.3, -0.9, scale);
                    //gl.PopMatrix();

                    //gl.PushMatrix();
                    //gl.Rotate(-90f, 1.0f, 0.0f, 0.0f);
                    //TextOutGL->PrintText(AnsiString((float)MaxZ + 1).SubString(1, 6), yy, 1.1, -1.0, scale);
                    //gl.PopMatrix();

                    //gl.PushMatrix();
                    //gl.Rotate(-90f, 0.0f, 0.0f, 1.0f);
                    //gl.Rotate(-90f, 0.0f, 1.0f, 0.0f);
                    //TextOutGL->PrintText(AnsiString((float)MaxX + 1).SubString(1, 6), yy, 1.1, 0.7, scale);
                    //gl.PopMatrix();
                }
            }
            catch (Exception ex)
            {
                throw;
            }
        }
    }
}
