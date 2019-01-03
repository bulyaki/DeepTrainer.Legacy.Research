//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using DeepTrainerTester.Properties;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using WeifenLuo.WinFormsUI.Docking;

namespace DeepTrainerTester
{

    [ToolboxItem(false)]
    public class DeepTrainerDockPaneCaptionInertButton : InertButtonBase
    {
        private Bitmap _hovered;
        private Bitmap _normal;
        private Bitmap _active;
        private Bitmap _pressed;
        private Bitmap _hoveredActive;
        private Bitmap _hoveredAutoHide;
        private Bitmap _autoHide;
        private Bitmap _pressedAutoHide;

        public DeepTrainerDockPaneCaptionInertButton(DockPaneCaptionBase dockPaneCaption, Bitmap hovered, Bitmap normal, Bitmap pressed, Bitmap hoveredActive, Bitmap active, Bitmap hoveredAutoHide = null, Bitmap autoHide = null, Bitmap pressedAutoHide = null)
        {
            m_dockPaneCaption = dockPaneCaption;
            _hovered = hovered;
            _normal = normal;
            _pressed = pressed;
            _hoveredActive = hoveredActive;
            _active = active;
            _hoveredAutoHide = hoveredAutoHide ?? hoveredActive;
            _autoHide = autoHide ?? active;
            _pressedAutoHide = pressedAutoHide ?? pressed;
            RefreshChanges();
        }

        private DockPaneCaptionBase m_dockPaneCaption;
        private DockPaneCaptionBase DockPaneCaption
        {
            get { return m_dockPaneCaption; }
        }

        public bool IsAutoHide
        {
            get { return DockPaneCaption.DockPane.IsAutoHide; }
        }

        public bool IsActive
        {
            get { return DockPaneCaption.DockPane.IsActivePane; }
        }

        public override Bitmap Image
        {
            get { return IsActive ? IsAutoHide ? _autoHide : _active : _normal; }
        }

        public override Bitmap HoverImage
        {
            get { return IsActive ? IsAutoHide ? _hoveredAutoHide : _hoveredActive : _hovered; }
        }

        public override Bitmap PressImage
        {
            get { return IsAutoHide ? _pressedAutoHide : _pressed; }
        }
    }

    [ToolboxItem(false)]
    internal class DeepTrainerDockPaneCaption : DockPaneCaptionBase
    {
        public static bool DisableCaption = false;

        #region consts
        private const int TextGapTop = 3;
        private const int TextGapBottom = 2;
        private const int TextGapLeft = 2;
        private const int TextGapRight = 3;
        private const int ButtonGapTop = 4;
        private const int ButtonGapBottom = 3;
        private const int ButtonGapBetween = 1;
        private const int ButtonGapLeft = 1;
        private const int ButtonGapRight = 5;
        #endregion

        private InertButtonBase m_buttonClose;
        private InertButtonBase ButtonClose
        {
            get
            {
                if (m_buttonClose == null)
                {
                    m_buttonClose = new DeepTrainerDockPaneCaptionInertButton(this,
                        DockPane.DockPanel.Theme.ImageService.DockPaneHover_Close,
                        DockPane.DockPanel.Theme.ImageService.DockPane_Close,
                        DockPane.DockPanel.Theme.ImageService.DockPanePress_Close,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActiveHover_Close,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActive_Close);
                    m_toolTip.SetToolTip(m_buttonClose, ToolTipClose);
                    m_buttonClose.Click += new EventHandler(Close_Click);
                    Controls.Add(m_buttonClose);
                }

                return m_buttonClose;
            }
        }

        private InertButtonBase m_buttonAutoHide;
        private InertButtonBase ButtonAutoHide
        {
            get
            {
                if (m_buttonAutoHide == null)
                {
                    m_buttonAutoHide = new DeepTrainerDockPaneCaptionInertButton(this,
                        DockPane.DockPanel.Theme.ImageService.DockPaneHover_Dock,
                        DockPane.DockPanel.Theme.ImageService.DockPane_Dock,
                        DockPane.DockPanel.Theme.ImageService.DockPanePress_Dock,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActiveHover_Dock,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActive_Dock,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActiveHover_AutoHide,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActive_AutoHide,
                        DockPane.DockPanel.Theme.ImageService.DockPanePress_AutoHide);
                    m_toolTip.SetToolTip(m_buttonAutoHide, ToolTipAutoHide);
                    m_buttonAutoHide.Click += new EventHandler(AutoHide_Click);
                    Controls.Add(m_buttonAutoHide);
                }

                return m_buttonAutoHide;
            }
        }

        private InertButtonBase m_buttonOptions;
        private InertButtonBase ButtonOptions
        {
            get
            {
                if (m_buttonOptions == null)
                {
                    m_buttonOptions = new DeepTrainerDockPaneCaptionInertButton(this,
                        DockPane.DockPanel.Theme.ImageService.DockPaneHover_Option,
                        DockPane.DockPanel.Theme.ImageService.DockPane_Option,
                        DockPane.DockPanel.Theme.ImageService.DockPanePress_Option,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActiveHover_Option,
                        DockPane.DockPanel.Theme.ImageService.DockPaneActive_Option);
                    m_toolTip.SetToolTip(m_buttonOptions, ToolTipOptions);
                    m_buttonOptions.Click += new EventHandler(Options_Click);
                    Controls.Add(m_buttonOptions);
                }
                return m_buttonOptions;
            }
        }

        private IContainer m_components;
        private IContainer Components
        {
            get { return m_components; }
        }

        private ToolTip m_toolTip;

        public DeepTrainerDockPaneCaption(DockPane pane) : base(pane)
        {
            SuspendLayout();

            //DockPane.DockPanel.Extender.Theme.ImageService = new ImageService(this);
            m_components = new Container();
            m_toolTip = new ToolTip(Components);

            ResumeLayout();
        }

        protected override void Dispose(bool disposing)
        {
            if (disposing)
                Components.Dispose();
            base.Dispose(disposing);
        }

        public Font TextFont
        {
            get { return DockPane.DockPanel.Theme.Skin.DockPaneStripSkin.TextFont; }
        }

        private static string _toolTipClose;
        private static string ToolTipClose
        {
            get
            {
                if (_toolTipClose == null)
                    _toolTipClose = DeepTrainerTester.Properties.Resources.DockPaneCaption_ToolTipClose;
                return _toolTipClose;
            }
        }

        private static string _toolTipOptions;
        private static string ToolTipOptions
        {
            get
            {
                if (_toolTipOptions == null)
                    _toolTipOptions = DeepTrainerTester.Properties.Resources.DockPaneCaption_ToolTipOptions;

                return _toolTipOptions;
            }
        }

        private static string _toolTipAutoHide;
        private static string ToolTipAutoHide
        {
            get
            {
                if (_toolTipAutoHide == null)
                    _toolTipAutoHide = DeepTrainerTester.Properties.Resources.DockPaneCaption_ToolTipAutoHide;
                return _toolTipAutoHide;
            }
        }

        private Color TextColor
        {
            get
            {
                if (DockPane.IsActivePane)
                    return DockPane.DockPanel.Theme.ColorPalette.ToolWindowCaptionActive.Text;
                else
                    return DockPane.DockPanel.Theme.ColorPalette.ToolWindowCaptionInactive.Text;
            }
        }

        private static TextFormatFlags _textFormat =
            TextFormatFlags.SingleLine |
            TextFormatFlags.EndEllipsis |
            TextFormatFlags.VerticalCenter;
        private TextFormatFlags TextFormat
        {
            get
            {
                if (RightToLeft == RightToLeft.No)
                    return _textFormat;
                else
                    return _textFormat | TextFormatFlags.RightToLeft | TextFormatFlags.Right;
            }
        }

        protected override int MeasureHeight()
        {
            if (DisableCaption)
            {
                return 0;
            }

            int height = TextFont.Height + TextGapTop + TextGapBottom;

            if (height < ButtonClose.Image.Height + ButtonGapTop + ButtonGapBottom)
                height = ButtonClose.Image.Height + ButtonGapTop + ButtonGapBottom;

            return height;
        }

        protected override void OnPaint(PaintEventArgs e)
        {
            base.OnPaint(e);
            DrawCaption(e.Graphics);
        }

        private void DrawCaption(Graphics g)
        {
            if (!DisableCaption)
            {
                if (ClientRectangle.Width == 0 || ClientRectangle.Height == 0)
                    return;

                Rectangle rect = ClientRectangle;
                var border = DockPane.DockPanel.Theme.ColorPalette.ToolWindowBorder;
                ToolWindowCaptionPalette palette;
                if (DockPane.IsActivePane)
                {
                    palette = DockPane.DockPanel.Theme.ColorPalette.ToolWindowCaptionActive;
                }
                else
                {
                    palette = DockPane.DockPanel.Theme.ColorPalette.ToolWindowCaptionInactive;
                }

                SolidBrush captionBrush = DockPane.DockPanel.Theme.PaintingService.GetBrush(palette.Background);
                g.FillRectangle(captionBrush, rect);

                g.DrawLine(DockPane.DockPanel.Theme.PaintingService.GetPen(border), rect.Left, rect.Top,
                    rect.Left, rect.Bottom);
                g.DrawLine(DockPane.DockPanel.Theme.PaintingService.GetPen(border), rect.Left, rect.Top,
                    rect.Right, rect.Top);
                g.DrawLine(DockPane.DockPanel.Theme.PaintingService.GetPen(border), rect.Right - 1, rect.Top,
                    rect.Right - 1, rect.Bottom);

                Rectangle rectCaption = rect;

                Rectangle rectCaptionText = rectCaption;
                rectCaptionText.X += TextGapLeft;
                rectCaptionText.Width -= TextGapLeft + TextGapRight;
                rectCaptionText.Width -= ButtonGapLeft + ButtonClose.Width + ButtonGapRight;
                if (ShouldShowAutoHideButton)
                    rectCaptionText.Width -= ButtonAutoHide.Width + ButtonGapBetween;
                if (HasTabPageContextMenu)
                    rectCaptionText.Width -= ButtonOptions.Width + ButtonGapBetween;
                rectCaptionText.Y += TextGapTop;
                rectCaptionText.Height -= TextGapTop + TextGapBottom;

                TextRenderer.DrawText(g, DockPane.CaptionText, TextFont, DrawHelper.RtlTransform(this, rectCaptionText), palette.Text, TextFormat);

                Rectangle rectDotsStrip = rectCaptionText;
                int textLength = (int)g.MeasureString(DockPane.CaptionText, TextFont).Width + TextGapLeft;
                rectDotsStrip.X += textLength;
                rectDotsStrip.Width -= textLength;
                rectDotsStrip.Height = ClientRectangle.Height;

                DrawDotsStrip(g, rectDotsStrip, palette.Grip);
            }
        }

        protected void DrawDotsStrip(Graphics g, Rectangle rectStrip, Color colorDots)
        {
            if (rectStrip.Width <= 0 || rectStrip.Height <= 0)
                return;

            var penDots = DockPane.DockPanel.Theme.PaintingService.GetPen(colorDots, 1);
            penDots.DashStyle = DashStyle.Custom;
            penDots.DashPattern = new float[] { 1, 3 };
            int positionY = rectStrip.Height / 2;

            g.DrawLine(penDots, rectStrip.X + 2, positionY, rectStrip.X + rectStrip.Width - 2, positionY);

            g.DrawLine(penDots, rectStrip.X, positionY - 2, rectStrip.X + rectStrip.Width, positionY - 2);
            g.DrawLine(penDots, rectStrip.X, positionY + 2, rectStrip.X + rectStrip.Width, positionY + 2);
        }

        protected override void OnLayout(LayoutEventArgs levent)
        {
            SetButtonsPosition();
            base.OnLayout(levent);
        }

        protected override void OnRefreshChanges()
        {
            SetButtons();
            Invalidate();
        }

        private bool CloseButtonEnabled
        {
            get { return (DockPane.ActiveContent != null) ? DockPane.ActiveContent.DockHandler.CloseButton : false; }
        }

        /// <summary>
        /// Determines whether the close button is visible on the content
        /// </summary>
        private bool CloseButtonVisible
        {
            get { return (DockPane.ActiveContent != null) ? DockPane.ActiveContent.DockHandler.CloseButtonVisible : false; }
        }

        private bool ShouldShowAutoHideButton
        {
            get { return !DockPane.IsFloat; }
        }

        private void SetButtons()
        {
            ButtonClose.Enabled = CloseButtonEnabled;
            ButtonClose.Visible = CloseButtonVisible;
            ButtonAutoHide.Visible = ShouldShowAutoHideButton;
            ButtonOptions.Visible = HasTabPageContextMenu;
            ButtonClose.RefreshChanges();
            ButtonAutoHide.RefreshChanges();
            ButtonOptions.RefreshChanges();

            SetButtonsPosition();
        }

        private void SetButtonsPosition()
        {
            // set the size and location for close and auto-hide buttons
            Rectangle rectCaption = ClientRectangle;
            int buttonWidth = ButtonClose.Image.Width;
            int buttonHeight = ButtonClose.Image.Height;

            Size buttonSize = new Size(buttonWidth, buttonHeight);
            int x = rectCaption.X + rectCaption.Width - ButtonGapRight - m_buttonClose.Width;
            int y = rectCaption.Y + ButtonGapTop;
            Point point = new Point(x, y);
            ButtonClose.Bounds = DrawHelper.RtlTransform(this, new Rectangle(point, buttonSize));

            // If the close button is not visible draw the auto hide button overtop.
            // Otherwise it is drawn to the left of the close button.
            if (CloseButtonVisible)
                point.Offset(-(buttonWidth + ButtonGapBetween), 0);

            ButtonAutoHide.Bounds = DrawHelper.RtlTransform(this, new Rectangle(point, buttonSize));
            if (ShouldShowAutoHideButton)
                point.Offset(-(buttonWidth + ButtonGapBetween), 0);
            ButtonOptions.Bounds = DrawHelper.RtlTransform(this, new Rectangle(point, buttonSize));
        }

        private void Close_Click(object sender, EventArgs e)
        {
            DockPane.CloseActiveContent();
        }

        private void AutoHide_Click(object sender, EventArgs e)
        {
            DockPane.DockState = DockHelper.ToggleAutoHideState(DockPane.DockState);
            if (DockHelper.IsDockStateAutoHide(DockPane.DockState))
            {
                DockPane.DockPanel.ActiveAutoHideContent = null;
                DockPane.NestedDockingStatus.NestedPanes.SwitchPaneWithFirstChild(DockPane);
            }
        }

        private void Options_Click(object sender, EventArgs e)
        {
            ShowTabPageContextMenu(PointToClient(Control.MousePosition));
        }

        protected override void OnRightToLeftChanged(EventArgs e)
        {
            base.OnRightToLeftChanged(e);
            PerformLayout();
        }

        protected override bool CanDragAutoHide
        {
            get { return true; }
        }
    }


        public class ImageService : IImageService
        {
            public Bitmap Dockindicator_PaneDiamond { get; internal set; }
            public Bitmap Dockindicator_PaneDiamond_Fill { get; internal set; }
            public Bitmap Dockindicator_PaneDiamond_Hotspot { get; internal set; }
            public Bitmap DockIndicator_PaneDiamond_HotspotIndex { get; internal set; }
            public Image DockIndicator_PanelBottom { get; internal set; }
            public Image DockIndicator_PanelFill { get; internal set; }
            public Image DockIndicator_PanelLeft { get; internal set; }
            public Image DockIndicator_PanelRight { get; internal set; }
            public Image DockIndicator_PanelTop { get; internal set; }
            public Bitmap DockPane_Close { get; internal set; }
            public Bitmap DockPane_List { get; internal set; }
            public Bitmap DockPane_Dock { get; internal set; }
            public Bitmap DockPaneActive_AutoHide { get; internal set; }
            public Bitmap DockPane_Option { get; internal set; }
            public Bitmap DockPane_OptionOverflow { get; internal set; }
            public Bitmap DockPaneActive_Close { get; }
            public Bitmap DockPaneActive_Dock { get; }
            public Bitmap DockPaneActive_Option { get; }
            public Bitmap DockPaneHover_Close { get; internal set; }
            public Bitmap DockPaneHover_List { get; internal set; }
            public Bitmap DockPaneHover_Dock { get; internal set; }
            public Bitmap DockPaneActiveHover_AutoHide { get; internal set; }
            public Bitmap DockPaneHover_Option { get; internal set; }
            public Bitmap DockPaneHover_OptionOverflow { get; internal set; }
            public Bitmap DockPanePress_Close { get; internal set; }
            public Bitmap DockPanePress_List { get; internal set; }
            public Bitmap DockPanePress_Dock { get; internal set; }
            public Bitmap DockPanePress_AutoHide { get; internal set; }
            public Bitmap DockPanePress_Option { get; internal set; }
            public Bitmap DockPanePress_OptionOverflow { get; internal set; }
            public Bitmap DockPaneActiveHover_Close { get; }
            public Bitmap DockPaneActiveHover_Dock { get; }
            public Bitmap DockPaneActiveHover_Option { get; }
            public Image TabHoverActive_Close { get; internal set; }
            public Image TabActive_Close { get; internal set; }
            public Image TabInactive_Close { get; internal set; }
            public Image TabHoverInactive_Close { get; internal set; }
            public Image TabHoverLostFocus_Close { get; internal set; }
            public Image TabLostFocus_Close { get; internal set; }
            public Image TabPressActive_Close { get; }
            public Image TabPressInactive_Close { get; }
            public Image TabPressLostFocus_Close { get; }

            readonly DockPanelColorPalette _palette;

            public ImageService(ThemeBase theme)
            {
                _palette = theme.ColorPalette;
                Dockindicator_PaneDiamond_Hotspot = DeepTrainerTester.Properties.Resources.Dockindicator_PaneDiamond_Hotspot;
                DockIndicator_PaneDiamond_HotspotIndex = DeepTrainerTester.Properties.Resources.DockIndicator_PaneDiamond_HotspotIndex;

                var arrow = _palette.DockTarget.GlyphArrow;
                var outerBorder = _palette.DockTarget.Border;
                var separator = _palette.DockTarget.ButtonBorder;
                var innerBorder = _palette.DockTarget.Background;
                var background = _palette.DockTarget.ButtonBackground;
                var window = _palette.DockTarget.GlyphBorder;
                var core = _palette.DockTarget.GlyphBackground;
                var drawCore = core.ToArgb() != background.ToArgb();

                using (var layerArrow = ImageServiceHelper.GetLayerImage(arrow, 32, theme.PaintingService))
                using (var layerWindow = ImageServiceHelper.GetLayerImage(window, 32, theme.PaintingService))
                using (var layerCore = drawCore ? ImageServiceHelper.GetLayerImage(core, 32, theme.PaintingService) : null)
                using (var layerBorder = ImageServiceHelper.GetBackground(innerBorder, outerBorder, 40, theme.PaintingService))
                using (var bottom = ImageServiceHelper.GetDockIcon(
                    DeepTrainerTester.Properties.Resources.MaskArrowBottom,
                    layerArrow,
                    DeepTrainerTester.Properties.Resources.MaskWindowBottom,
                    layerWindow,
                    DeepTrainerTester.Properties.Resources.MaskDock,
                    background,
                    theme.PaintingService,
                    DeepTrainerTester.Properties.Resources.MaskCoreBottom,
                    layerCore,
                    separator))
                using (var center = ImageServiceHelper.GetDockIcon(
                    null,
                    null,
                    DeepTrainerTester.Properties.Resources.MaskWindowCenter,
                    layerWindow,
                    DeepTrainerTester.Properties.Resources.MaskDock,
                    background,
                    theme.PaintingService,
                    DeepTrainerTester.Properties.Resources.MaskCoreCenter,
                    layerCore,
                    separator))
                using (var left = ImageServiceHelper.GetDockIcon(
                    DeepTrainerTester.Properties.Resources.MaskArrowLeft,
                    layerArrow,
                    DeepTrainerTester.Properties.Resources.MaskWindowLeft,
                    layerWindow,
                    DeepTrainerTester.Properties.Resources.MaskDock,
                    background,
                    theme.PaintingService,
                    DeepTrainerTester.Properties.Resources.MaskCoreLeft,
                    layerCore,
                    separator))
                using (var right = ImageServiceHelper.GetDockIcon(
                    DeepTrainerTester.Properties.Resources.MaskArrowRight,
                    layerArrow,
                    DeepTrainerTester.Properties.Resources.MaskWindowRight,
                    layerWindow,
                    DeepTrainerTester.Properties.Resources.MaskDock,
                    background,
                    theme.PaintingService,
                    DeepTrainerTester.Properties.Resources.MaskCoreRight,
                    layerCore,
                    separator))
                using (var top = ImageServiceHelper.GetDockIcon(
                    DeepTrainerTester.Properties.Resources.MaskArrowTop,
                    layerArrow,
                    DeepTrainerTester.Properties.Resources.MaskWindowTop,
                    layerWindow,
                    DeepTrainerTester.Properties.Resources.MaskDock,
                    background,
                    theme.PaintingService,
                    DeepTrainerTester.Properties.Resources.MaskCoreTop,
                    layerCore,
                    separator))
                {
                    DockIndicator_PanelBottom = ImageServiceHelper.GetDockImage(bottom, layerBorder);
                    DockIndicator_PanelFill = ImageServiceHelper.GetDockImage(center, layerBorder);
                    DockIndicator_PanelLeft = ImageServiceHelper.GetDockImage(left, layerBorder);
                    DockIndicator_PanelRight = ImageServiceHelper.GetDockImage(right, layerBorder);
                    DockIndicator_PanelTop = ImageServiceHelper.GetDockImage(top, layerBorder);

                    using (var five = ImageServiceHelper.GetFiveBackground(Resources.MaskDockFive, innerBorder, outerBorder, theme.PaintingService))
                    {
                        Dockindicator_PaneDiamond = ImageServiceHelper.CombineFive(five, bottom, center, left, right, top);
                        Dockindicator_PaneDiamond_Fill = ImageServiceHelper.CombineFive(five, bottom, center, left, right, top);
                    }
                }

                TabActive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabSelectedActive.Button, _palette.TabSelectedActive.Background);
                TabInactive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabUnselectedHovered.Button, _palette.TabUnselectedHovered.Background);
                TabLostFocus_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabSelectedInactive.Button, _palette.TabSelectedInactive.Background);
                TabHoverActive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonSelectedActiveHovered.Glyph, _palette.TabButtonSelectedActiveHovered.Background, _palette.TabButtonSelectedActiveHovered.Border);
                TabHoverInactive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonUnselectedTabHoveredButtonHovered.Glyph, _palette.TabButtonUnselectedTabHoveredButtonHovered.Background, _palette.TabButtonUnselectedTabHoveredButtonHovered.Border);
                TabHoverLostFocus_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonSelectedInactiveHovered.Glyph, _palette.TabButtonSelectedInactiveHovered.Background, _palette.TabButtonSelectedInactiveHovered.Border);

                TabPressActive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonSelectedActivePressed.Glyph, _palette.TabButtonSelectedActivePressed.Background, _palette.TabButtonSelectedActivePressed.Border);
                TabPressInactive_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonUnselectedTabHoveredButtonPressed.Glyph, _palette.TabButtonUnselectedTabHoveredButtonPressed.Background, _palette.TabButtonUnselectedTabHoveredButtonPressed.Border);
                TabPressLostFocus_Close = ImageServiceHelper.GetImage(Resources.MaskTabClose, _palette.TabButtonSelectedInactivePressed.Glyph, _palette.TabButtonSelectedInactivePressed.Background, _palette.TabButtonSelectedInactivePressed.Border);

                DockPane_List = ImageServiceHelper.GetImage(Resources.MaskTabList, _palette.OverflowButtonDefault.Glyph, _palette.MainWindowActive.Background);
                DockPane_OptionOverflow = ImageServiceHelper.GetImage(Resources.MaskTabOverflow, _palette.OverflowButtonDefault.Glyph, _palette.MainWindowActive.Background);

                DockPaneHover_List = ImageServiceHelper.GetImage(Resources.MaskTabList, _palette.OverflowButtonHovered.Glyph, _palette.OverflowButtonHovered.Background, _palette.OverflowButtonHovered.Border);
                DockPaneHover_OptionOverflow = ImageServiceHelper.GetImage(Resources.MaskTabOverflow, _palette.OverflowButtonHovered.Glyph, _palette.OverflowButtonHovered.Background, _palette.OverflowButtonHovered.Border);

                DockPanePress_List = ImageServiceHelper.GetImage(Resources.MaskTabList, _palette.OverflowButtonPressed.Glyph, _palette.OverflowButtonPressed.Background, _palette.OverflowButtonPressed.Border);
                DockPanePress_OptionOverflow = ImageServiceHelper.GetImage(Resources.MaskTabOverflow, _palette.OverflowButtonPressed.Glyph, _palette.OverflowButtonPressed.Background, _palette.OverflowButtonPressed.Border);

                DockPane_Close = ImageServiceHelper.GetImage(Resources.MaskToolWindowClose, _palette.ToolWindowCaptionInactive.Button, _palette.ToolWindowCaptionInactive.Background);
                DockPane_Dock = ImageServiceHelper.GetImage(Resources.MaskToolWindowDock, _palette.ToolWindowCaptionInactive.Button, _palette.ToolWindowCaptionInactive.Background);
                DockPane_Option = ImageServiceHelper.GetImage(Resources.MaskToolWindowOption, _palette.ToolWindowCaptionInactive.Button, _palette.ToolWindowCaptionInactive.Background);

                DockPaneActive_Close = ImageServiceHelper.GetImage(Resources.MaskToolWindowClose, _palette.ToolWindowCaptionActive.Button, _palette.ToolWindowCaptionActive.Background);
                DockPaneActive_Dock = ImageServiceHelper.GetImage(Resources.MaskToolWindowDock, _palette.ToolWindowCaptionActive.Button, _palette.ToolWindowCaptionActive.Background);
                DockPaneActive_Option = ImageServiceHelper.GetImage(Resources.MaskToolWindowOption, _palette.ToolWindowCaptionActive.Button, _palette.ToolWindowCaptionActive.Background);
                DockPaneActive_AutoHide = ImageServiceHelper.GetImage(Resources.MaskToolWindowAutoHide, _palette.ToolWindowCaptionActive.Button, _palette.ToolWindowCaptionActive.Background);

                DockPaneHover_Close = ImageServiceHelper.GetImage(Resources.MaskToolWindowClose, _palette.ToolWindowCaptionButtonInactiveHovered.Glyph, _palette.ToolWindowCaptionButtonInactiveHovered.Background, _palette.ToolWindowCaptionButtonInactiveHovered.Border);
                DockPaneHover_Dock = ImageServiceHelper.GetImage(Resources.MaskToolWindowDock, _palette.ToolWindowCaptionButtonInactiveHovered.Glyph, _palette.ToolWindowCaptionButtonInactiveHovered.Background, _palette.ToolWindowCaptionButtonInactiveHovered.Border);
                DockPaneHover_Option = ImageServiceHelper.GetImage(Resources.MaskToolWindowOption, _palette.ToolWindowCaptionButtonInactiveHovered.Glyph, _palette.ToolWindowCaptionButtonInactiveHovered.Background, _palette.ToolWindowCaptionButtonInactiveHovered.Border);

                DockPaneActiveHover_Close = ImageServiceHelper.GetImage(Resources.MaskToolWindowClose, _palette.ToolWindowCaptionButtonActiveHovered.Glyph, _palette.ToolWindowCaptionButtonActiveHovered.Background, _palette.ToolWindowCaptionButtonActiveHovered.Border);
                DockPaneActiveHover_Dock = ImageServiceHelper.GetImage(Resources.MaskToolWindowDock, _palette.ToolWindowCaptionButtonActiveHovered.Glyph, _palette.ToolWindowCaptionButtonActiveHovered.Background, _palette.ToolWindowCaptionButtonActiveHovered.Border);
                DockPaneActiveHover_Option = ImageServiceHelper.GetImage(Resources.MaskToolWindowOption, _palette.ToolWindowCaptionButtonActiveHovered.Glyph, _palette.ToolWindowCaptionButtonActiveHovered.Background, _palette.ToolWindowCaptionButtonActiveHovered.Border);
                DockPaneActiveHover_AutoHide = ImageServiceHelper.GetImage(Resources.MaskToolWindowAutoHide, _palette.ToolWindowCaptionButtonActiveHovered.Glyph, _palette.ToolWindowCaptionButtonActiveHovered.Background, _palette.ToolWindowCaptionButtonActiveHovered.Border);

                DockPanePress_Close = ImageServiceHelper.GetImage(Resources.MaskToolWindowClose, _palette.ToolWindowCaptionButtonPressed.Glyph, _palette.ToolWindowCaptionButtonPressed.Background, _palette.ToolWindowCaptionButtonPressed.Border);
                DockPanePress_Dock = ImageServiceHelper.GetImage(Resources.MaskToolWindowDock, _palette.ToolWindowCaptionButtonPressed.Glyph, _palette.ToolWindowCaptionButtonPressed.Background, _palette.ToolWindowCaptionButtonPressed.Border);
                DockPanePress_Option = ImageServiceHelper.GetImage(Resources.MaskToolWindowOption, _palette.ToolWindowCaptionButtonPressed.Glyph, _palette.ToolWindowCaptionButtonPressed.Background, _palette.ToolWindowCaptionButtonPressed.Border);
                DockPanePress_AutoHide = ImageServiceHelper.GetImage(Resources.MaskToolWindowAutoHide, _palette.ToolWindowCaptionButtonPressed.Glyph, _palette.ToolWindowCaptionButtonPressed.Background, _palette.ToolWindowCaptionButtonPressed.Border);
            }
        }
    
}
