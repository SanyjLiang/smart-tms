package com.zeroone.star.bizoffice.mapper.notice;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.zeroone.star.bizoffice.entity.notice.NoticeDO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeVisibleRangeDTO;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;
import org.apache.ibatis.annotations.Delete;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：通知/公告 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @version 1.0.0
 */
public interface NoticeMapper extends BaseMapper<NoticeDO> {

    /**
     * 逻辑删除
     * @param id
     */
    @Delete("update t_notice set deleted_flag = 1 where notice_id = #{id}")
    void logicDelete(String id);

    /**
     * 分页查询通知/公告列表（关联分类表取分类名、员工表取创建人名称）
     *
     * @param page  分页参数
     * @param query 查询条件
     * @return 分页结果
     */
    IPage<NoticeVO> selectNoticePage(IPage<NoticeVO> page, @Param("query") NoticeQuery query);

    /**
     * 查询分类名称
     *
     * @param noticeTypeId 分类Id
     * @return 分类名称
     */
    String selectNoticeTypeName(@Param("noticeTypeId") Long noticeTypeId);

    /**
     * 查询通知/公告的可见范围（员工取实际姓名，部门取部门名称）
     *
     * @param noticeId 通知/公告Id
     * @return 可见范围列表
     */
    List<NoticeVisibleRangeDTO> selectVisibleRangeList(@Param("noticeId") Long noticeId);
}
