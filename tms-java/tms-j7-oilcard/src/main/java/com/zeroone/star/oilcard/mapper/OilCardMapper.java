package com.zeroone.star.oilcard.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.oilcard.entity.OilCard;
import com.zeroone.star.oilcard.entity.OilCardDO;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardQuery;
import com.zeroone.star.project.vo.j7.oil.oilm.OilCardVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.math.BigDecimal;
import java.util.List;


/**
 * <p>描述：油卡数据库映射器</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
@Mapper
public interface OilCardMapper extends BaseMapper<OilCard> {
    /**
     * 分页查询油卡信息
     * @param page 分页对象
     * @param query 查询参数
     * @return 油卡信息列表
     */
    List<OilCardVO> selectOilCardPage(Page<OilCardVO> page, @Param("q") OilCardQuery query);

    /**
     * 普通查询油卡核心字段（不加锁，用于获取主副卡关联关系）
     * @param id 油卡 ID
     * @return 油卡核心字段，不存在时返回 null
     */
    OilCardDO selectDoById(@Param("id") long id);

    /**
     * 行锁查询油卡（并发金额操作场景）
     * @param id 油卡 ID
     * @return 油卡核心字段，不存在时返回 null
     */
    OilCardDO selectForUpdate(@Param("id") long id);

    /**
     * 更新计划充值金额（绝对值）
     * @param id 油卡 ID
     * @param amount 目标金额
     * @return 影响行数
     */
    int updatePlanRechargeAmount(@Param("id") long id, @Param("amount") BigDecimal amount);

    /**
     * 计划充值金额增量更新
     * @param id 油卡 ID
     * @param amount 增加金额
     * @return 影响行数
     */
    int updatePlanRechargeAmountByIncrement(@Param("id") long id, @Param("amount") BigDecimal amount);

    /**
     * 更新油卡余额
     * @param id 油卡 ID
     * @param amount 目标余额
     * @return 影响行数
     */
    int updateBalance(@Param("id") long id, @Param("amount") BigDecimal amount);

    /**
     * 禁用油卡（挂失圈回）
     * @param id 油卡 ID
     * @return 影响行数
     */
    int disableById(@Param("id") long id);
}
