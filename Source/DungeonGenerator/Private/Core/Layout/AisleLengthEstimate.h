/**
 * @author      Shun Moriya
 * @copyright   2026- Shun Moriya
 * All Rights Reserved.
 */

/**
 * @file
 * Estimates the length of the corridor that connects two rooms.
 * 2つの部屋をつなぐ通路の長さを見積もります。
 */

#pragma once
#include "../RoomGeneration/Room.h"
#include <cstdint>
#include <cstdlib>

namespace dungeon
{
	/**
	 * @brief 1次元の範囲同士の隙間をグリッド数で返します。
	 * @return 範囲が接している、または重なっている場合は0を返します。
	 */
	[[nodiscard]] inline int32_t CalculateRoomIntervalGap(const int32_t min0, const int32_t max0, const int32_t min1, const int32_t max1) noexcept
	{
		if (max0 < min1)
		{
			return min1 - max0;
		}
		if (max1 < min0)
		{
			return min0 - max1;
		}
		return 0;
	}

	/**
	 * @brief 2つの部屋の外周同士の水平方向の隙間を、X軸とY軸の合計で返します。
	 * @return 単位はグリッドです。水平方向に重なっている部屋では0を返します。
	 */
	[[nodiscard]] inline int32_t CalculateRoomHorizontalGap(const Room& room0, const Room& room1) noexcept
	{
		const int32_t gapX = CalculateRoomIntervalGap(room0.GetLeft(), room0.GetRight(), room1.GetLeft(), room1.GetRight());
		const int32_t gapY = CalculateRoomIntervalGap(room0.GetTop(), room0.GetBottom(), room1.GetTop(), room1.GetBottom());
		return gapX + gapY;
	}

	/**
	 * @brief 2つの部屋の床の高さの差を返します。
	 * @return 単位はグリッドです。部屋の高さではなく床の位置で比べます。
	 */
	[[nodiscard]] inline int32_t CalculateRoomFloorDifference(const Room& room0, const Room& room1) noexcept
	{
		return std::abs(room0.GetBackground() - room1.GetBackground());
	}

	/**
	 * @brief 2つの部屋をつなぐ通路の長さをグリッド数で見積もります。
	 *
	 * 通路は1グリッド上がるごとに水平方向へ1グリッド進むため、床の高さの差と同じだけ
	 * 水平方向の距離が必要です。水平方向の隙間が床の高さの差より短い場合、通路は一度
	 * 部屋から離れてから戻る必要があり、足りない分の往復だけ長くなります。
	 * そのため、水平方向の隙間が床の高さの差と等しいときに見積もりが最短になります。
	 *
	 * 門の前後に必要な平坦な区間や方向転換は含めない概算です。
	 * 真上に積まれた部屋を近いと判定しないための比較用の値として使用してください。
	 *
	 * @return 水平方向の隙間をh、床の高さの差をvとしたとき、h >= vならばh、
	 *         それ以外は2v - hを返します。同じ階の部屋では水平方向の隙間と一致します。
	 */
	[[nodiscard]] inline int32_t EstimateAisleLength(const Room& room0, const Room& room1) noexcept
	{
		const int32_t horizontalGap = CalculateRoomHorizontalGap(room0, room1);
		const int32_t floorDifference = CalculateRoomFloorDifference(room0, room1);
		if (horizontalGap >= floorDifference)
		{
			return horizontalGap;
		}

		const int32_t missingHorizontalRun = floorDifference - horizontalGap;
		return floorDifference + missingHorizontalRun;
	}
}
