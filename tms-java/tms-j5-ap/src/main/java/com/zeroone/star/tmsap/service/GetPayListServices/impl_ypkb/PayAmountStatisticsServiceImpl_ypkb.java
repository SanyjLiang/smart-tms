package com.zeroone.star.tmsap.service.GetPayListServices.impl_ypkb;

import org.springframework.util.StringUtils;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.j5.ap.ypkb.PayAmountStatisticsVO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import com.zeroone.star.tmsap.mapper.TPayOrderMapper;
import com.zeroone.star.tmsap.service.GetPayListServices.PayAmountStatisticsService_ypkb;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.List;
import java.util.Map;

@Service
@RequiredArgsConstructor
public class PayAmountStatisticsServiceImpl_ypkb implements PayAmountStatisticsService_ypkb {

    // 构造器注入付款单 mapper
    private final TPayOrderMapper payOrderMapper;

    /**
     * 获取付款单金额统计信息
     * @param query 筛选条件，复用付款单列表的查询对象
     * @return 付款单金额统计信息
     */
    @Override
    public PayAmountStatisticsVO getPayAmountStatistics(GetApPageListQuery query) {
        // 创建 MP 的 lambda 查询构造器，用来拼接 SQL 语句
        QueryWrapper<TPayOrder> wrapper = new QueryWrapper<>();

        // 按时间筛选
        // 时间用左闭右开，大于等于当天零点，小于次日零点。
        if (query.getCreateStartTime() != null) {
            // 查询创建时间 >= 起始日期当天零点的记录
            wrapper.ge("create_time", query.getCreateStartTime().atStartOfDay());
        }
        if (query.getCreateEndTime() != null) {
            // 查询创建时间 < 结束日期次日零点的记录
            wrapper.lt("create_time", query.getCreateEndTime().plusDays(1).atStartOfDay());
        }

        // 关键字模糊查询
        // 查询付款单号和备注
        if (StringUtils.hasText(query.getKeyword())) {
            // 去首尾空格
            String kw = query.getKeyword().trim();
            // 使用 and 括号包裹，防止 OR 条件导致整个 SQL 条件优先级混乱
            wrapper.and(w -> w.like("pay_order_number", kw)
                    .or().like("remark", kw));
        }

        // 不查具体数据，只让数据库返回聚合计算后的结果
        wrapper.select("COUNT(*) AS order_count",
                "IFNULL(SUM(payable_total_amount), 0) AS payable_cash_amount",
                "IFNULL(SUM(paid_total_amount), 0) AS paid_amount");

        // 执行查询并处理结果
        // 无 group by，正常情况必定返回 1 行统计结果（空表则为 0）
        // selectMaps 直接接收自定义的聚合字段，不需要映射成实体类
        List<Map<String, Object>> rows = payOrderMapper.selectMaps(wrapper);
        // 如果返回空列表，返回空 Map ，防止空指针异常
        Map<String, Object> row = rows.isEmpty() ? Map.of() : rows.get(0);
        // 封装返回给前端的 VO
        PayAmountStatisticsVO vo = new PayAmountStatisticsVO();
        // 单据数量：判断是否为 null，是则给0L，否则强转为 Number 再取 long 值
        vo.setOrderCount(row.get("order_count") == null
                ? 0L : ((Number) row.get("order_count")).longValue());
        // 应付金额：调用自定义的 toDecimal 安全转换
        vo.setPayableCashAmount(toDecimal(row.get("payable_cash_amount")));
        // 已付金额：调用自定义的 toDecimal 安全转换
        vo.setPaidAmount(toDecimal(row.get("paid_amount")));

        return vo;
    }

    /**
     * 安全地将 Object 转换为 BigDecimal
     * @param value 要转换的 Object
     * @return 转换后的 BigDecimal，如果 value 为空则返回 0
     */
    private static BigDecimal toDecimal(Object value) {
        // 如果为空，返回 0
        if (value == null) return BigDecimal.ZERO.setScale(2, RoundingMode.HALF_UP);
        // 如果已经是 BigDecimal，直接返回；否则利用字符串构造 BigDecimal
        BigDecimal decimal = value instanceof BigDecimal bd ? bd : new BigDecimal(value.toString());
        // 转换为 2 位小数，四舍五入
        return decimal.setScale(2, RoundingMode.HALF_UP);
    }
}
