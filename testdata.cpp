#include "testdata.h"
#include <QDate>

QVector<Product> TestData::generateProducts() {
    QVector<Product> products;
    
    // 添加100个精心设计的产品数据
    products.append(Product("P001", "联想拯救者Y7000P", "15.6寸, i7-12700H, 16GB, 512GB SSD, RTX 3060", 8999.00, "联想集团", 15, 5));
    products.append(Product("P002", "罗技G502 HERO", "有线, 16000DPI, 11键", 399.00, "罗技", 45, 10));
    products.append(Product("P003", "雷蛇黑寡妇蜘蛛V3", "机械键盘, 绿轴, RGB", 899.00, "雷蛇", 25, 8));
    products.append(Product("P004", "戴尔UltraSharp U2723QE", "27寸, 4K, IPS, USB-C", 2999.00, "戴尔", 8, 3));
    products.append(Product("P005", "西部数据My Passport", "5TB, USB 3.2, 移动硬盘", 599.00, "西部数据", 35, 10));
    products.append(Product("P006", "索尼WH-1000XM4", "无线蓝牙, 降噪耳机", 1999.00, "索尼", 20, 5));
    products.append(Product("P007", "苹果iPhone 14 Pro", "128GB, 紫色", 7999.00, "苹果", 12, 3));
    products.append(Product("P008", "华为MatePad 11", "11寸, 128GB, 麒麟985", 2499.00, "华为", 18, 5));
    products.append(Product("P009", "思科RV345", "企业级路由器, 双核1.2GHz", 3999.00, "思科", 6, 2));
    products.append(Product("P010", "惠普 LaserJet Pro MFP", "A4, 黑白激光, 打印复印扫描", 1299.00, "惠普", 10, 3));
    products.append(Product("P011", "佳能 EOS R6", "全画幅无反, 2010万像素", 15999.00, "佳能", 3, 1));
    products.append(Product("P012", "爱普生L3250", "A4, 彩色喷墨, 连供", 899.00, "爱普生", 22, 5));
    products.append(Product("P013", "明基GV10", "便携投影仪, 720P, 200流明", 2299.00, "明基", 14, 3));
    products.append(Product("P014", "JBL Charge 5", "蓝牙音箱, 防水, 20小时续航", 799.00, "JBL", 30, 8));
    products.append(Product("P015", "BOSE SoundLink Revolve+", "360度环绕, 蓝牙音箱", 1999.00, "BOSE", 11, 3));
    products.append(Product("P016", "微软Xbox无线手柄", "碳纤维版, 蓝牙", 499.00, "微软", 28, 10));
    products.append(Product("P017", "Oculus Quest 2", "VR头盔, 128GB", 2499.00, "Meta", 9, 2));
    products.append(Product("P018", "三星Galaxy Watch5", "44mm, 蓝牙版, 智能手表", 1999.00, "三星", 16, 5));
    products.append(Product("P019", "小米手环7", "1.62寸AMOLED, 心率监测", 249.00, "小米", 50, 15));
    products.append(Product("P020", "亚马逊Kindle Paperwhite", "6.8寸, 32GB, 无光屏", 998.00, "亚马逊", 25, 8));
    products.append(Product("P021", "华硕ROG STRIX B650E-F", "AM5主板, DDR5, PCIe 5.0", 2199.00, "华硕", 7, 2));
    products.append(Product("P022", "技嘉AORUS Z790", "LGA1700, DDR5, WiFi 6E", 3299.00, "技嘉", 5, 1));
    products.append(Product("P023", "TP-Link Archer AX73", "WiFi 6, 2975Mbps, 千兆端口", 499.00, "TP-Link", 18, 5));
    products.append(Product("P024", "H3C S5130S-28P-EI", "24口千兆, 4口万兆, 交换机", 4999.00, "H3C", 4, 1));
    products.append(Product("P025", "APC Back-UPS 700VA", "不间断电源, 6个插座", 399.00, "APC", 15, 3));
    products.append(Product("P026", "群晖DS220+", "双盘位NAS, 四核2.0GHz", 3299.00, "群晖", 6, 2));
    products.append(Product("P027", "金士顿Fury Beast", "32GB, DDR4 3200MHz", 1199.00, "金士顿", 40, 10));
    products.append(Product("P028", "英伟达GeForce RTX 4090", "24GB GDDR6X, 显卡", 15999.00, "英伟达", 2, 1));
    products.append(Product("P029", "英特尔酷睿i9-13900K", "24核32线程, 5.8GHz", 4899.00, "英特尔", 8, 2));
    products.append(Product("P030", "三星980 PRO", "2TB, NVMe SSD", 1699.00, "三星", 22, 5));
    products.append(Product("P031", "西部数据Red Plus", "8TB, 3.5寸, NAS硬盘", 1599.00, "西部数据", 13, 3));
    products.append(Product("P032", "华硕DVD刻录机", "SATA, 内置", 199.00, "华硕", 25, 5));
    products.append(Product("P033", "创新Sound Blaster Audigy FX", "7.1声道, 声卡", 399.00, "创新", 12, 3));
    products.append(Product("P034", "网件Nighthawk R7000", "AC1900, 千兆路由器", 899.00, "网件", 11, 3));
    products.append(Product("P035", "Zoom H1N", "手持录音笔, XY立体声", 1299.00, "Zoom", 9, 2));
    products.append(Product("P036", "贝尔金USB-C集线器", "7合1, HDMI+PD+USB", 299.00, "贝尔金", 33, 10));
    products.append(Product("P037", "绿联Type-C转HDMI", "4K@60Hz, 转换器", 149.00, "绿联", 45, 15));
    products.append(Product("P038", "先锋BD-R", "25GB, 蓝光刻录盘", 19.00, "先锋", 100, 30));
    products.append(Product("P039", "酷冷至尊MasterBox Q300L", "中塔机箱, 钢化玻璃", 299.00, "酷冷至尊", 17, 5));
    products.append(Product("P040", "安钛克NEON 750W", "80Plus金牌, 全模组", 699.00, "安钛克", 14, 3));
    products.append(Product("P041", "海韵Focus GX-650", "650W, 80Plus金牌", 599.00, "海韵", 16, 4));
    products.append(Product("P042", "猫头鹰NH-D15", "双塔风冷, LGA/AMD兼容", 599.00, "猫头鹰", 12, 3));
    products.append(Product("P043", "九州风神玄冰400", "塔式风冷, Intel/AMD", 89.00, "九州风神", 35, 10));
    products.append(Product("P044", "振华冰山战将", "120mm, RGB风扇", 49.00, "振华", 60, 20));
    products.append(Product("P045", "雷柏VT200", "游戏鼠标, 16000DPI", 199.00, "雷柏", 28, 8));
    products.append(Product("P046", "罗技MX Master 3", "无线鼠标, 多设备切换", 699.00, "罗技", 15, 3));
    products.append(Product("P047", "樱桃MX Board 10.0", "机械键盘, 蓝轴", 1299.00, "樱桃", 8, 2));
    products.append(Product("P048", "海盗船K70 RGB MK.2", "机械键盘, 青轴", 899.00, "海盗船", 11, 3));
    products.append(Product("P049", "LG 27GP850-B", "27寸, 1440P, 165Hz, Nano IPS", 2799.00, "LG", 7, 2));
    products.append(Product("P050", "华硕TUF GAMING VG27AQ", "27寸, 1440P, 165Hz, IPS", 2499.00, "华硕", 9, 3));
    
    // 添加更多产品以达到100个
    products.append(Product("P051", "闪迪Extreme Pro", "128GB, SDXC, V30, UHS-II", 599.00, "闪迪", 20, 5));
    products.append(Product("P052", "东芝Canvio Basics", "1TB, USB 3.0, 移动硬盘", 399.00, "东芝", 30, 10));
    products.append(Product("P053", "Beats Studio Buds", "真无线, 主动降噪", 1199.00, "苹果", 18, 5));
    products.append(Product("P054", "一加 Nord 2T", "128GB, 5G智能手机", 2299.00, "一加", 13, 3));
    products.append(Product("P055", "荣耀平板8", "12寸, 128GB", 1499.00, "荣耀", 16, 5));
    products.append(Product("P056", "华硕RT-AX88U", "WiFi 6, 5400Mbps", 1999.00, "华硕", 8, 2));
    products.append(Product("P057", "兄弟HL-2250DN", "黑白激光打印机", 1299.00, "兄弟", 10, 3));
    products.append(Product("P058", "尼康Z5", "全画幅微单, 2430万像素", 13999.00, "尼康", 2, 1));
    products.append(Product("P059", "富士胶片X-T30 II", "APS-C, 2610万像素", 6999.00, "富士", 5, 2));
    products.append(Product("P060", "极米H3S", "智能投影仪, 1920x1080", 3999.00, "极米", 7, 2));
    products.append(Product("P061", "哈曼卡顿Aura Studio", "360度, 蓝牙音箱", 1499.00, "哈曼卡顿", 12, 3));
    products.append(Product("P062", "索尼SRS-RA3000", "360临场音效, 蓝牙音箱", 2999.00, "索尼", 6, 2));
    products.append(Product("P063", "任天堂Switch Pro", "原装Pro手柄", 599.00, "任天堂", 22, 8));
    products.append(Product("P064", "HTC VIVE Cosmos", "PC VR头显", 5999.00, "HTC", 3, 1));
    products.append(Product("P065", "华为Watch GT 3", "46mm, 智能手表", 1599.00, "华为", 14, 5));
    products.append(Product("P066", "佳明Forerunner 255", "GPS运动手表", 2499.00, "佳明", 9, 2));
    products.append(Product("P067", "Fitbit Charge 5", "健康追踪器", 1299.00, "Fitbit", 17, 5));
    products.append(Product("P068", "掌阅iReader Smart X", "10.3寸, 电子书阅读器", 1999.00, "掌阅", 11, 3));
    products.append(Product("P069", "机械革命蛟龙16", "16寸, i7-12700H, RTX 3070Ti", 9999.00, "机械革命", 6, 2));
    products.append(Product("P070", "微星MEG Z690 ACE", "LGA1700, DDR5, WiFi 6E", 4299.00, "微星", 4, 1));
    products.append(Product("P071", "华擎B650M Pro RS", "AM5, DDR5, Micro ATX", 1199.00, "华擎", 9, 3));
    products.append(Product("P072", "水星D12GB", "1200M, WiFi 6, 路由器", 299.00, "水星", 25, 8));
    products.append(Product("P073", "锐捷EG210G-P", "企业级, 千兆, 8口交换机", 1299.00, "锐捷", 7, 2));
    products.append(Product("P074", "华为USG6500", "下一代防火墙", 8999.00, "华为", 2, 1));
    products.append(Product("P075", "山特TGBOX 850", "850VA, 在线式UPS", 1299.00, "山特", 10, 3));
    products.append(Product("P076", "铁威马TNAS TD4-421", "四盘位, 10GbE", 4999.00, "铁威马", 3, 1));
    products.append(Product("P077", "海盗船Vengeance LPX", "16GB, DDR4 3200MHz", 699.00, "海盗船", 35, 10));
    products.append(Product("P078", "影驰RTX 3080", "10GB GDDR6X, 显卡", 6999.00, "影驰", 4, 1));
    products.append(Product("P079", "AMD Ryzen 7 7700X", "8核16线程, 4.5GHz", 2499.00, "AMD", 12, 3));
    products.append(Product("P080", "铠侠RC20", "1TB, NVMe SSD", 599.00, "铠侠", 28, 8));
    products.append(Product("P081", "希捷IronWolf", "4TB, 3.5寸, NAS硬盘", 899.00, "希捷", 15, 4));
    products.append(Product("P082", "华硕DRW-24D5MT", "SATA, 内置刻录机", 169.00, "华硕", 20, 5));
    products.append(Product("P083", "得胜CA6", "7.1声道, USB声卡", 299.00, "得胜", 18, 5));
    products.append(Product("P084", "华为WS5200", "千兆, 双频, 路由器", 199.00, "华为", 32, 10));
    products.append(Product("P085", "TASCAM DR-40X", "四轨, 手持录音机", 2499.00, "TASCAM", 6, 2));
    products.append(Product("P086", "山泽U308", "USB 3.0, 8口集线器", 149.00, "山泽", 40, 15));
    products.append(Product("P087", "奥尼C200", "1080P, 网络摄像头", 199.00, "奥尼", 35, 10));
    products.append(Product("P088", "爱国者蜂巢", "中塔机箱, 侧透", 199.00, "爱国者", 25, 8));
    products.append(Product("P089", "长城金牌500W", "80Plus金牌, ATX", 399.00, "长城", 18, 5));
    products.append(Product("P090", "超频三红海mini", "塔式风冷, 92mm", 69.00, "超频三", 50, 20));
    products.append(Product("P091", "达尔优A87", "机械键盘, 茶轴", 399.00, "达尔优", 16, 5));
    products.append(Product("P092", "双飞燕N-820D", "有线鼠标, 2000DPI", 89.00, "双飞燕", 60, 25));
    products.append(Product("P093", "艾尔莎幻雷者RX 6600", "8GB GDDR6, 显卡", 1999.00, "艾尔莎", 5, 2));
    products.append(Product("P094", "七彩虹战斧C.H610M", "LGA1700, DDR4, mATX", 499.00, "七彩虹", 15, 5));
    products.append(Product("P095", "腾达AC6", "AC1200, 双频, 路由器", 149.00, "腾达", 30, 10));
    products.append(Product("P096", "华为S5720-28P-LI-AC", "24口千兆, 4口万兆, 交换机", 7999.00, "华为", 3, 1));
    products.append(Product("P097", "深信服NGAF", "下一代防火墙", 12999.00, "深信服", 1, 1));
    products.append(Product("P098", "易事特EA900H", "900VA, 后备式UPS", 999.00, "易事特", 12, 3));
    products.append(Product("P099", "威联通TS-453D", "四盘位, 2.5GbE, NAS", 3999.00, "威联通", 4, 1));
    products.append(Product("P100", "芝奇Trident Z5", "32GB, DDR5 5600MHz", 1899.00, "芝奇", 10, 3));
    
    return products;
}

void TestData::initializeInventory(InventoryManager *manager) {
    QVector<Product> products = generateProducts();
    
    for (const auto &product : products) {
        manager->addProduct(product);
    }
    
    // 添加一些库存操作记录
    QDate currentDate = QDate::currentDate();
    
    // 为一些产品添加入库记录
    manager->stockIn("P001", 20, "采购部张三", currentDate.addDays(-30));
    manager->stockIn("P002", 50, "采购部李四", currentDate.addDays(-28));
    manager->stockIn("P003", 30, "采购部王五", currentDate.addDays(-25));
    manager->stockIn("P004", 12, "采购部赵六", currentDate.addDays(-22));
    manager->stockIn("P005", 40, "采购部钱七", currentDate.addDays(-20));
    
    // 为一些产品添加出库记录
    manager->stockOut("P001", 5, "销售部小明", currentDate.addDays(-15));
    manager->stockOut("P002", 5, "市场部小红", currentDate.addDays(-14));
    manager->stockOut("P003", 5, "技术部小刚", currentDate.addDays(-12));
    manager->stockOut("P004", 4, "设计部小丽", currentDate.addDays(-10));
    manager->stockOut("P005", 5, "行政部小强", currentDate.addDays(-8));
    
    // 添加更多操作记录
    manager->stockIn("P006", 25, "采购部张三", currentDate.addDays(-18));
    manager->stockOut("P006", 5, "销售部小明", currentDate.addDays(-5));
    
    manager->stockIn("P007", 15, "采购部李四", currentDate.addDays(-25));
    manager->stockOut("P007", 3, "销售部小明", currentDate.addDays(-10));
    
    manager->stockIn("P008", 20, "采购部王五", currentDate.addDays(-20));
    manager->stockOut("P008", 2, "销售部小红", currentDate.addDays(-7));
    
    manager->stockIn("P009", 8, "采购部赵六", currentDate.addDays(-30));
    manager->stockOut("P009", 2, "IT部小刚", currentDate.addDays(-15));
    
    manager->stockIn("P010", 12, "采购部钱七", currentDate.addDays(-22));
    manager->stockOut("P010", 2, "行政部小强", currentDate.addDays(-3));
}