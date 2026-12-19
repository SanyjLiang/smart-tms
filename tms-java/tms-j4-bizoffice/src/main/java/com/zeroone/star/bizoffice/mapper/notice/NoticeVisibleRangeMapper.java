package com.zeroone.star.bizoffice.mapper.notice;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.bizoffice.entity.notice.NoticeVisibleRangeDO;
import org.apache.ibatis.annotations.Delete;
import org.apache.ibatis.annotations.Insert;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：通知公告可见范围 Mapper 接口（对应表 t_notice_visible_range）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
public interface NoticeVisibleRangeMapper extends BaseMapper<NoticeVisibleRangeDO> {

    /**
     * 按通知/公告ID删除可见范围记录（修改时先删除旧记录）
     *
     * @param noticeId 通知/公告ID
     * @return 删除条数
     */
    @Delete("DELETE FROM t_notice_visible_range WHERE notice_id = #{noticeId}")
    int deleteByNoticeId(@Param("noticeId") Long noticeId);

    /**
     * 批量插入可见范围记录
     *
     * @param list 可见范围记录集合
     * @return 插入条数
     */
    @Insert("<script>" +
            "INSERT INTO t_notice_visible_range (notice_id, data_type, data_id, create_time) VALUES " +
            "<foreach collection='list' item='item' separator=','>" +
            "(#{item.noticeId}, #{item.dataType}, #{item.dataId}, #{item.createTime})" +
            "</foreach>" +
            "</script>")
    int insertBatch(@Param("list") List<NoticeVisibleRangeDO> list);
}
