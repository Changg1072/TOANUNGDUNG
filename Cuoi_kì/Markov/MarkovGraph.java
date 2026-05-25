package Cuoi_kì.Markov;

import javax.swing.*;
import javax.swing.border.EmptyBorder;
import java.awt.*;
import java.awt.geom.Point2D;
import java.awt.geom.QuadCurve2D;

public class MarkovGraph extends JFrame {

    private GraphPanel graphPanel;
    private JTextArea inputArea;

    public MarkovGraph() {
        setTitle("Markov Chain State Diagram - Dynamic Input");
        setSize(1100, 800);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout());

        // --- BẢNG ĐIỀU KHIỂN BÊN TRÁI (NHẬP LIỆU) ---
        JPanel controlPanel = new JPanel(new BorderLayout(10, 10));
        controlPanel.setPreferredSize(new Dimension(300, 0));
        controlPanel.setBorder(new EmptyBorder(15, 15, 15, 15));
        controlPanel.setBackground(Color.WHITE);

        JLabel titleLabel = new JLabel("Nhập Ma Trận Xác Suất:");
        titleLabel.setFont(new Font("Segoe UI", Font.BOLD, 16));
        controlPanel.add(titleLabel, BorderLayout.NORTH);

        // Khởi tạo ma trận mặc định cho Text Area
        String defaultMatrix = "0 0.5 0.3 0.2\n" +
                               "0.1 0.2 0.55 0.15\n" +
                               "0.4 0.3 0.2 0.1\n" +
                               "0 0.25 0.35 0.4";
        
        inputArea = new JTextArea(defaultMatrix);
        inputArea.setFont(new Font("Consolas", Font.PLAIN, 16)); // Font monospace cho dễ căn cột
        inputArea.setMargin(new Insets(10, 10, 10, 10));
        JScrollPane scrollPane = new JScrollPane(inputArea);
        controlPanel.add(scrollPane, BorderLayout.CENTER);

        JButton drawButton = new JButton("Cập Nhật Đồ Thị");
        drawButton.setFont(new Font("Segoe UI", Font.BOLD, 14));
        drawButton.setBackground(new Color(59, 130, 246));
        drawButton.setForeground(Color.WHITE);
        drawButton.setFocusPainted(false);
        drawButton.setCursor(new Cursor(Cursor.HAND_CURSOR));
        drawButton.setPreferredSize(new Dimension(0, 40));
        
        // Bắt sự kiện khi bấm nút
        drawButton.addActionListener(e -> updateGraphFromInput());
        controlPanel.add(drawButton, BorderLayout.SOUTH);

        add(controlPanel, BorderLayout.WEST);

        // --- BẢN VẼ ĐỒ THỊ BÊN PHẢI ---
        graphPanel = new GraphPanel();
        add(graphPanel, BorderLayout.CENTER);
        
        // Load lần đầu
        updateGraphFromInput();
    }

    // Hàm đọc dữ liệu từ JTextArea và chuyển thành mảng double[][]
    private void updateGraphFromInput() {
        try {
            String text = inputArea.getText().trim();
            if (text.isEmpty()) throw new Exception("Vui lòng không để trống.");

            String[] lines = text.split("\n");
            int n = lines.length;
            double[][] newMatrix = new double[n][n];

            for (int i = 0; i < n; i++) {
                // Tách các số bằng khoảng trắng (space hoặc tab)
                String[] tokens = lines[i].trim().split("\\s+");
                if (tokens.length != n) {
                    throw new Exception("Ma trận phải là ma trận vuông (số cột = số hàng)!\nLỗi ở dòng " + (i + 1));
                }
                for (int j = 0; j < n; j++) {
                    newMatrix[i][j] = Double.parseDouble(tokens[j]);
                }
            }

            // Gửi dữ liệu mới qua GraphPanel và yêu cầu vẽ lại
            graphPanel.setMatrix(newMatrix);
            
        } catch (NumberFormatException ex) {
            JOptionPane.showMessageDialog(this, "Chỉ được nhập số, không chứa chữ cái hay ký tự đặc biệt!", "Lỗi Dữ Liệu", JOptionPane.ERROR_MESSAGE);
        } catch (Exception ex) {
            JOptionPane.showMessageDialog(this, ex.getMessage(), "Lỗi Định Dạng", JOptionPane.ERROR_MESSAGE);
        }
    }

    public static void main(String[] args) {
        // Cài đặt giao diện Look And Feel hệ thống để nút bấm và thanh cuộn đẹp hơn
        try {
            UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName());
        } catch (Exception ignored) {}

        SwingUtilities.invokeLater(() -> {
            new MarkovGraph().setVisible(true);
        });
    }
}

class GraphPanel extends JPanel {
    private double[][] P = new double[0][0];
    private Point[] nodes = new Point[0];
    private final int NODE_RADIUS = 35; 
    
    // Sẽ tự động tính toán lại tâm đồ thị dựa trên kích thước panel thực tế
    private int centerX = 400; 
    private int centerY = 400; 
    private int layoutRadius = 250; 

    public GraphPanel() {
        setBackground(new Color(248, 249, 250)); 
    }

    // Hàm nhận ma trận mới và tính toán lại
    public void setMatrix(double[][] matrix) {
        this.P = matrix;
        calculateNodes();
        repaint(); // Xóa và vẽ lại màn hình
    }

    private void calculateNodes() {
        int n = P.length;
        if (n == 0) return;
        
        nodes = new Point[n];
        
        // Đảm bảo đồ thị tự động co giãn vừa vặn khi thêm nhiều đỉnh
        int panelWidth = getWidth() > 0 ? getWidth() : 800;
        int panelHeight = getHeight() > 0 ? getHeight() : 800;
        centerX = panelWidth / 2;
        centerY = panelHeight / 2;
        layoutRadius = Math.min(panelWidth, panelHeight) / 2 - 100;

        for (int i = 0; i < n; i++) {
            double angle = 2 * Math.PI * i / n - Math.PI / 2; 
            int x = (int) (centerX + layoutRadius * Math.cos(angle));
            int y = (int) (centerY + layoutRadius * Math.sin(angle));
            nodes[i] = new Point(x, y);
        }
    }

    // Tính toán lại tọa độ mỗi khi kéo giãn kích thước cửa sổ
    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        
        if (P.length == 0 || nodes.length == 0) return;
        
        // Cập nhật lại tâm nếu người dùng kéo to/nhỏ cửa sổ
        calculateNodes(); 

        Graphics2D g2 = (Graphics2D) g;
        g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
        g2.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_ON);

        g2.setStroke(new BasicStroke(2.0f, BasicStroke.CAP_ROUND, BasicStroke.JOIN_ROUND));
        g2.setFont(new Font("Segoe UI", Font.BOLD, 14));

        for (int i = 0; i < P.length; i++) {
            for (int j = 0; j < P[i].length; j++) {
                if (P[i][j] > 0) {
                    if (i == j) {
                        drawSelfLoop(g2, nodes[i], P[i][j]);
                    } else {
                        drawCurvedEdge(g2, nodes[i], nodes[j], P[i][j]);
                    }
                }
            }
        }

        for (int i = 0; i < nodes.length; i++) {
            drawNode(g2, nodes[i], String.valueOf(i + 1));
        }
    }

    private void drawNode(Graphics2D g2, Point p, String label) {
        g2.setColor(new Color(0, 0, 0, 30));
        g2.fillOval(p.x - NODE_RADIUS + 3, p.y - NODE_RADIUS + 3, NODE_RADIUS * 2, NODE_RADIUS * 2);

        g2.setColor(new Color(59, 130, 246)); 
        g2.fillOval(p.x - NODE_RADIUS, p.y - NODE_RADIUS, NODE_RADIUS * 2, NODE_RADIUS * 2);

        g2.setColor(Color.WHITE);
        g2.setFont(new Font("Segoe UI", Font.BOLD, 24));
        FontMetrics fm = g2.getFontMetrics();
        int textWidth = fm.stringWidth(label);
        int textHeight = fm.getAscent();
        g2.drawString(label, p.x - textWidth / 2, p.y + textHeight / 2 - 2);
    }

    private void drawCurvedEdge(Graphics2D g2, Point p1, Point p2, double probability) {
        double dx = p2.x - p1.x;
        double dy = p2.y - p1.y;
        double dist = Math.sqrt(dx * dx + dy * dy);

        double nx = -dy / dist;
        double ny = dx / dist;

        double curveOffset = 45.0; 
        double cx = (p1.x + p2.x) / 2.0 + nx * curveOffset;
        double cy = (p1.y + p2.y) / 2.0 + ny * curveOffset;

        Point2D.Double start = getEdgePoint(p1, cx, cy, NODE_RADIUS);
        Point2D.Double end = getEdgePoint(p2, cx, cy, NODE_RADIUS + 2); 

        QuadCurve2D q = new QuadCurve2D.Double();
        q.setCurve(start.x, start.y, cx, cy, end.x, end.y);
        
        g2.setColor(new Color(100, 116, 139)); 
        g2.draw(q);

        drawArrowHead(g2, end.x, end.y, cx, cy);

        g2.setColor(new Color(15, 23, 42)); 
        g2.drawString(String.valueOf(probability), (float) cx - 10, (float) cy + 5);
    }

    private void drawSelfLoop(Graphics2D g2, Point p, double probability) {
        g2.setColor(new Color(100, 116, 139));
        
        double angleToCenter = Math.atan2(p.y - centerY, p.x - centerX); 
        
        int loopSize = 50;
        int dx = (int) (Math.cos(angleToCenter) * NODE_RADIUS);
        int dy = (int) (Math.sin(angleToCenter) * NODE_RADIUS);
        
        int startAngle = (int) Math.toDegrees(-angleToCenter) - 135;

        g2.drawArc(p.x + dx - loopSize / 2, p.y + dy - loopSize / 2, loopSize, loopSize, startAngle, 270);
        
        g2.setColor(new Color(15, 23, 42));
        int textX = p.x + (int) (Math.cos(angleToCenter) * (NODE_RADIUS + loopSize + 5));
        int textY = p.y + (int) (Math.sin(angleToCenter) * (NODE_RADIUS + loopSize + 5));
        g2.drawString(String.valueOf(probability), textX - 10, textY + 5);
    }

    private Point2D.Double getEdgePoint(Point center, double targetX, double targetY, int radius) {
        double dx = targetX - center.x;
        double dy = targetY - center.y;
        double angle = Math.atan2(dy, dx);
        return new Point2D.Double(
            center.x + radius * Math.cos(angle),
            center.y + radius * Math.sin(angle)
        );
    }

    private void drawArrowHead(Graphics2D g2, double tipX, double tipY, double cx, double cy) {
        double angle = Math.atan2(tipY - cy, tipX - cx);
        int arrowSize = 10;
        
        Polygon arrowHead = new Polygon();
        arrowHead.addPoint((int) tipX, (int) tipY);
        arrowHead.addPoint((int) (tipX - arrowSize * Math.cos(angle - Math.PI / 6)),
                           (int) (tipY - arrowSize * Math.sin(angle - Math.PI / 6)));
        arrowHead.addPoint((int) (tipX - arrowSize * Math.cos(angle + Math.PI / 6)),
                           (int) (tipY - arrowSize * Math.sin(angle + Math.PI / 6)));
        
        g2.fill(arrowHead);
    }
}