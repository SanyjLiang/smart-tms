#pragma once

#include "BaseDAO.h"
#include "domain/do/pic/PicDO.h"

// t_pic 的基础数据访问对象。
// 当前车辆修改和文件接口没有直接使用 t_pic。
// 历史轮播图实现表明 t_pic 属于独立图片投放数据，因此普通文件上传不应顺带写 t_pic。
// 这里提供独立 CRUD 供后续图片投放业务接入。
class PicDAO : public BaseDAO
{
public:
    // 插入图片元数据，返回受影响行数。
    // zo_tms.t_pic.pic_id 不是 AUTO_INCREMENT，Service 必须在调用前生成并设置主键。
    int insertPic(const PicDO& data);

    // 按图片 ID 和企业 ID 查询，避免读取其他企业的图片。
    PtrPicDO selectPicById(
        int64_t picId,
        int64_t enterpriseId);

    // 只更新 DO 中已经赋值的字段，同时限定图片所属企业。
    int updatePic(
        const PicDO& data,
        int64_t enterpriseId);

    // t_pic 没有 deleted_flag，因此这里执行真实删除。
    int deletePic(
        int64_t picId,
        int64_t enterpriseId);
};
