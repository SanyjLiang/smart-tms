package com.zeroone.star.project.j2.sl.cl;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogAddDTO;
import com.zeroone.star.project.dto.j2.sl.cl.ChangeLogModifyDTO;
import com.zeroone.star.project.query.j2.sl.cl.ChangeLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.cl.ChangeLogVO;
import io.swagger.v3.oas.annotations.tags.Tag;

/**
 * <p>描述：系统日志-更新日志接口定义</p>
 *
 * @author 你的名字
 * @version 1.0.0
 */
@Tag(name = "更新日志")
public interface ChangeLogApis {

    /** 获取更新日志列表（条件+分页） */
    JsonVO<PageDTO<ChangeLogVO>> queryChangeLog(ChangeLogQuery condition);

    /** 获取更新日志详情 */
    JsonVO<ChangeLogVO> queryChangeLogDetail(Long changeLogId);

    /** 新增更新日志 */
    JsonVO<String> addChangeLog(ChangeLogAddDTO dto);

    /** 修改更新日志 */
    JsonVO<String> modifyChangeLog(ChangeLogModifyDTO dto);
}
