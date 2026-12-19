package com.zeroone.star.project.j7.oil.oilm;

import org.springframework.http.ResponseEntity;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * 油卡操作接口契约，由油卡模块的 Controller 实现。
 *
 * <p>当前约定方法参数和返回类型，HTTP 映射及参数绑定位于 Controller。
 * 业务尚未实现时返回 HTTP 501；后续确定领域模型后再统一调整请求和响应。</p>
 */
public interface OilCardApis {

    /**
     * 将副卡指定金额圈回关联主卡，是否支持部分圈回需与团队确认。
     *
     * @param oilCardId 副卡 ID
     * @param amount 圈回金额，单位元
     * @param remark 可选操作备注
     * @return 操作响应；当前仅返回尚未实现的提示
     */
    ResponseEntity<String> recall(Long oilCardId, BigDecimal amount, String remark);

    /**
     * 按规则圈回副卡余额并禁用副卡，圈回金额由后端计算。
     *
     * @param oilCardId 副卡 ID
     * @param remark 可选操作备注
     * @return 操作响应；当前仅返回尚未实现的提示
     */
    ResponseEntity<String> lostRecall(Long oilCardId, String remark);

    /**
     * 从关联主卡向单张副卡分配金额。
     *
     * @param oilCardId 接收金额的副卡 ID
     * @param amount 分配金额，单位元
     * @param remark 可选操作备注
     * @return 操作响应；当前仅返回尚未实现的提示
     */
    ResponseEntity<String> distribute(Long oilCardId, BigDecimal amount, String remark);

    /**
     * 按条件分页获取油卡交易记录。
     *
     * @param oilCardId 油卡 ID
     * @param recordType 可选交易类型，编码由团队统一
     * @param startTime 可选开始时间
     * @param endTime 可选结束时间
     * @param pageIndex 页码
     * @param pageSize 每页条数
     * @return 查询响应；当前仅返回尚未实现的提示
     */
    ResponseEntity<String> queryRecords(Long oilCardId, Integer recordType,
                                      LocalDateTime startTime, LocalDateTime endTime,
                                      Long pageIndex, Long pageSize);
}
